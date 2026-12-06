#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "geo_types.hpp"
#include "ww1.hpp"

class KittyCanvas
{
public:
    using RgbaBuffer = std::vector<uint8_t>;

    KittyCanvas(int width, int height, double min_lon = -12.0, double max_lon = 36.0, double min_lat = 34.0, double max_lat = 62.0)
        : width_(width), height_(height), min_lon_(min_lon), max_lon_(max_lon), min_lat_(min_lat), max_lat_(max_lat)
    {
    }

    RgbaBuffer bake_map(const EuropeMap& map, const Ww1MonthStage* stage = nullptr) const
    {
        RgbaBuffer rgba(static_cast<size_t>(width_) * static_cast<size_t>(height_) * 4, 0);

        for (size_t i = 0; i < rgba.size(); i += 4)
        {
            rgba[i + 0] = 12;
            rgba[i + 1] = 20;
            rgba[i + 2] = 38;
            rgba[i + 3] = 255;
        }

        struct RingBox
        {
            const std::vector<GeoPoint>* ring;
            double min_x;
            double max_x;
            double min_y;
            double max_y;
            bool is_germany;
        };

        std::vector<RingBox> boxes;
        for (const auto& shape : map.shapes)
        {
            bool is_germany = is_german_entity(shape.name);
            for (const auto& ring : shape.rings)
            {
                if (ring.size() < 3)
                {
                    continue;
                }
                double bx0 = ring[0].lon, bx1 = ring[0].lon;
                double by0 = ring[0].lat, by1 = ring[0].lat;
                for (const auto& pt : ring)
                {
                    if (pt.lon < bx0) bx0 = pt.lon;
                    if (pt.lon > bx1) bx1 = pt.lon;
                    if (pt.lat < by0) by0 = pt.lat;
                    if (pt.lat > by1) by1 = pt.lat;
                }
                if (bx1 < min_lon_ || bx0 > max_lon_ || by1 < min_lat_ || by0 > max_lat_)
                {
                    continue;
                }
                boxes.push_back({&ring, bx0, bx1, by0, by1, is_germany});
            }
        }

        bool aftermath_mode = (stage != nullptr && stage->is_aftermath);

        for (int y = 0; y < height_; ++y)
        {
            double v = 1.0 - (static_cast<double>(y) + 0.5) / static_cast<double>(height_);
            double lat = min_lat_ + v * (max_lat_ - min_lat_);

            for (int x = 0; x < width_; ++x)
            {
                double u = (static_cast<double>(x) + 0.5) / static_cast<double>(width_);
                double lon = min_lon_ + u * (max_lon_ - min_lon_);

                for (const auto& b : boxes)
                {
                    if (lon < b.min_x || lon > b.max_x || lat < b.min_y || lat > b.max_y)
                    {
                        continue;
                    }
                    if (point_in_ring(lon, lat, *b.ring))
                    {
                        size_t idx = (static_cast<size_t>(y) * static_cast<size_t>(width_) + static_cast<size_t>(x)) * 4;
                        if (b.is_germany)
                        {
                            if (aftermath_mode)
                            {
                                rgba[idx + 0] = 217;
                                rgba[idx + 1] = 175;
                                rgba[idx + 2] = 102;
                                rgba[idx + 3] = 255;
                            }
                            else
                            {
                                rgba[idx + 0] = 239;
                                rgba[idx + 1] = 68;
                                rgba[idx + 2] = 68;
                                rgba[idx + 3] = 255;
                            }
                        }
                        else
                        {
                            rgba[idx + 0] = 71;
                            rgba[idx + 1] = 85;
                            rgba[idx + 2] = 105;
                            rgba[idx + 3] = 255;

                            if (!aftermath_mode && stage != nullptr)
                            {
                                for (const auto& z : stage->controlled_zones)
                                {
                                    if (z.polygon.size() >= 3 && point_in_ring(lon, lat, z.polygon))
                                    {
                                        rgba[idx + 0] = z.r;
                                        rgba[idx + 1] = z.g;
                                        rgba[idx + 2] = z.b;
                                        rgba[idx + 3] = 255;
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }

        if (stage != nullptr)
        {
            for (const auto& front : stage->fronts)
            {
                for (size_t i = 0; i + 1 < front.points.size(); ++i)
                {
                    draw_segment(rgba,
                                 front.points[i].lon, front.points[i].lat,
                                 front.points[i + 1].lon, front.points[i + 1].lat,
                                 front.r, front.g, front.b, 2);
                }
            }
        }

        return rgba;
    }

    void render_rgba(const RgbaBuffer& rgba, const std::string& header_text) const
    {
        std::string b64 = base64_encode(rgba);
        std::string out;
        out.reserve(b64.size() + 512);

        out += "\033[H\033[2J";
        out += "\033_Ga=d\033\\";

        const size_t chunk_size = 4096;
        for (size_t offset = 0; offset < b64.size(); offset += chunk_size)
        {
            size_t len = std::min(chunk_size, b64.size() - offset);
            bool is_first = (offset == 0);
            bool has_more = (offset + len < b64.size());

            out += "\033_G";
            if (is_first)
            {
                out += "a=T,f=32,s=" + std::to_string(width_) + ",v=" + std::to_string(height_);
            }
            if (has_more)
            {
                out += (is_first ? ",m=1;" : "m=1;");
            }
            else
            {
                out += (is_first ? ",m=0;" : "m=0;");
            }
            out.append(b64.data() + offset, len);
            out += "\033\\";
        }

        out += "\n\n" + header_text + "\n";
        std::cout << out << std::flush;
    }

private:
    static bool is_german_entity(const std::string& name)
    {
        std::string lower;
        lower.reserve(name.size());
        for (unsigned char c : name)
        {
            lower.push_back(static_cast<char>(std::tolower(c)));
        }
        return lower.find("germany") != std::string::npos ||
               lower.find("german") != std::string::npos ||
               lower.find("prussia") != std::string::npos;
    }

    void draw_segment(RgbaBuffer& rgba, double lon0, double lat0, double lon1, double lat1, uint8_t r, uint8_t g, uint8_t b, int radius) const
    {
        double x0 = ((lon0 - min_lon_) / (max_lon_ - min_lon_)) * static_cast<double>(width_);
        double y0 = (1.0 - (lat0 - min_lat_) / (max_lat_ - min_lat_)) * static_cast<double>(height_);
        double x1 = ((lon1 - min_lon_) / (max_lon_ - min_lon_)) * static_cast<double>(width_);
        double y1 = (1.0 - (lat1 - min_lat_) / (max_lat_ - min_lat_)) * static_cast<double>(height_);

        double dx = x1 - x0;
        double dy = y1 - y0;
        int steps = std::max(1, static_cast<int>(std::max(std::abs(dx), std::abs(dy))) + 1);

        for (int s = 0; s <= steps; ++s)
        {
            double t = static_cast<double>(s) / static_cast<double>(steps);
            int cx = static_cast<int>(std::lround(x0 + t * dx));
            int cy = static_cast<int>(std::lround(y0 + t * dy));

            for (int oy = -radius; oy <= radius; ++oy)
            {
                for (int ox = -radius; ox <= radius; ++ox)
                {
                    int px = cx + ox;
                    int py = cy + oy;
                    if (px >= 0 && px < width_ && py >= 0 && py < height_)
                    {
                        size_t idx = (static_cast<size_t>(py) * static_cast<size_t>(width_) + static_cast<size_t>(px)) * 4;
                        rgba[idx + 0] = r;
                        rgba[idx + 1] = g;
                        rgba[idx + 2] = b;
                        rgba[idx + 3] = 255;
                    }
                }
            }
        }
    }

    bool point_in_ring(double lon, double lat, const std::vector<GeoPoint>& ring) const
    {
        bool inside = false;
        for (size_t i = 0, j = ring.size() - 1; i < ring.size(); j = i++)
        {
            double xi = ring[i].lon;
            double yi = ring[i].lat;
            double xj = ring[j].lon;
            double yj = ring[j].lat;

            double dy = (yj - yi);
            if (std::abs(dy) < 1e-12)
            {
                dy = (dy >= 0.0) ? 1e-12 : -1e-12;
            }

            bool intersect = ((yi > lat) != (yj > lat)) &&
                             (lon < (xj - xi) * (lat - yi) / dy + xi);
            if (intersect)
            {
                inside = !inside;
            }
        }
        return inside;
    }

    static std::string base64_encode(const RgbaBuffer& data)
    {
        static const char tbl[] =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        std::string res;
        res.reserve(((data.size() + 2) / 3) * 4);

        for (size_t i = 0; i < data.size(); i += 3)
        {
            uint32_t octet_a = data[i];
            uint32_t octet_b = (i + 1 < data.size()) ? data[i + 1] : 0;
            uint32_t octet_c = (i + 2 < data.size()) ? data[i + 2] : 0;
            uint32_t triple = (octet_a << 16) | (octet_b << 8) | octet_c;

            res.push_back(tbl[(triple >> 18) & 0x3F]);
            res.push_back(tbl[(triple >> 12) & 0x3F]);
            res.push_back((i + 1 < data.size()) ? tbl[(triple >> 6) & 0x3F] : '=');
            res.push_back((i + 2 < data.size()) ? tbl[triple & 0x3F] : '=');
        }
        return res;
    }

    int width_;
    int height_;
    double min_lon_;
    double max_lon_;
    double min_lat_;
    double max_lat_;
};
