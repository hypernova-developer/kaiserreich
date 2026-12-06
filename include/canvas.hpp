#pragma once

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "geo_types.hpp"

class TerminalCanvas
{
public:
    TerminalCanvas(int width, int height, double min_lon = -12.0, double max_lon = 36.0, double min_lat = 34.0, double max_lat = 62.0)
        : width_(width), height_(height), min_lon_(min_lon), max_lon_(max_lon), min_lat_(min_lat), max_lat_(max_lat), grid_(height, std::vector<Cell>(width))
    {
    }

    void clear(const std::string& bg_ansi = "")
    {
        for (auto& row : grid_)
        {
            for (auto& c : row)
            {
                c.glyph = " ";
                c.fg.clear();
                c.bg = bg_ansi;
            }
        }
    }

    void plot(int x, int y, const std::string& glyph, const std::string& fg, const std::string& bg = "")
    {
        if (x >= 0 && x < width_ && y >= 0 && y < height_)
        {
            grid_[y][x].glyph = glyph;
            grid_[y][x].fg = fg;
            if (!bg.empty())
            {
                grid_[y][x].bg = bg;
            }
        }
    }

    bool point_in_ring(double lon, double lat, const std::vector<GeoPoint>& ring) const
    {
        bool inside = false;
        if (ring.size() < 3)
        {
            return false;
        }

        for (size_t i = 0, j = ring.size() - 1; i < ring.size(); j = i++)
        {
            double xi = ring[i].lon;
            double yi = ring[i].lat;
            double xj = ring[j].lon;
            double yj = ring[j].lat;

            bool intersect = ((yi > lat) != (yj > lat)) &&
                             (lon < (xj - xi) * (lat - yi) / ((yj - yi) == 0.0 ? 1e-12 : (yj - yi)) + xi);
            if (intersect)
            {
                inside = !inside;
            }
        }
        return inside;
    }

    void draw_map(const EuropeMap& map)
    {
        clear("\033[48;2;12;20;38m");

        const std::string germany_fg = "\033[38;2;248;113;113m";
        const std::string other_fg = "\033[38;2;148;163;184m";

        double mid_lat_rad = ((min_lat_ + max_lat_) * 0.5) * (M_PI / 180.0);
        double lon_scale = std::cos(mid_lat_rad);

        for (int y = 0; y < height_; ++y)
        {
            double v = 1.0 - (static_cast<double>(y) + 0.5) / static_cast<double>(height_);
            double lat = min_lat_ + v * (max_lat_ - min_lat_);

            for (int x = 0; x < width_; ++x)
            {
                double u = (static_cast<double>(x) + 0.5) / static_cast<double>(width_);
                double lon = min_lon_ + u * (max_lon_ - min_lon_);

                for (const auto& shape : map.shapes)
                {
                    bool hit = false;
                    for (const auto& ring : shape.rings)
                    {
                        if (point_in_ring(lon, lat, ring))
                        {
                            hit = true;
                            break;
                        }
                    }

                    if (hit)
                    {
                        bool is_germany = (shape.name.find("Germany") != std::string::npos);
                        std::string fg = is_germany ? germany_fg : other_fg;
                        std::string glyph = is_germany ? "█" : "▒";
                        (void)lon_scale;
                        plot(x, y, glyph, fg);
                        break;
                    }
                }
            }
        }
    }

    void render(const std::string& header_text) const
    {
        std::string out;
        out.reserve(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 18 + 512);
        out += "\033[H\033[2J";

        for (int y = 0; y < height_; ++y)
        {
            for (int x = 0; x < width_; ++x)
            {
                const auto& c = grid_[y][x];
                out += "\033[0m";
                out += c.fg;
                out += c.bg;
                out += c.glyph;
            }
            out += "\033[0m\n";
        }

        out += "\n" + header_text + "\n";
        std::cout << out << std::flush;
    }

private:
    struct Cell
    {
        std::string glyph = " ";
        std::string fg;
        std::string bg;
    };

    int width_;
    int height_;
    double min_lon_;
    double max_lon_;
    double min_lat_;
    double max_lat_;
    std::vector<std::vector<Cell>> grid_;
};
