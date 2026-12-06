#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "geo_types.hpp"
#include "json.hpp"

using json = nlohmann::json;

inline bool in_europe_box(double lon, double lat)
{
    return lon >= -12.0 && lon <= 36.0 && lat >= 34.0 && lat <= 62.0;
}

inline void collect_ring(const json& ring_json, std::vector<GeoPoint>& out_ring, bool& touches_europe)
{
    out_ring.clear();
    out_ring.reserve(ring_json.size());

    for (const auto& pt : ring_json)
    {
        if (pt.is_array() && pt.size() >= 2)
        {
            double lon = pt[0].get<double>();
            double lat = pt[1].get<double>();
            if (in_europe_box(lon, lat))
            {
                touches_europe = true;
            }
            out_ring.push_back({lon, lat});
        }
    }
}

inline EuropeMap load_europe_geojson(int year, const std::string& path)
{
    EuropeMap map;
    map.year = year;

    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Failed to open file: " << path << "\n";
        return map;
    }

    json data;
    file >> data;

    if (!data.contains("features") || !data["features"].is_array())
    {
        return map;
    }

    for (const auto& feat : data["features"])
    {
        std::string country_name = "Unknown";
        if (feat.contains("properties") && feat["properties"].is_object())
        {
            const auto& props = feat["properties"];
            for (const char* key : {"NAME", "name", "ADMIN", "country"})
            {
                if (props.contains(key) && props[key].is_string())
                {
                    country_name = props[key].get<std::string>();
                    break;
                }
            }
        }

        if (!feat.contains("geometry") || !feat["geometry"].is_object())
        {
            continue;
        }

        const auto& geom = feat["geometry"];
        if (!geom.contains("type") || !geom.contains("coordinates"))
        {
            continue;
        }

        std::string type = geom["type"].get<std::string>();
        const auto& coords = geom["coordinates"];

        CountryShape shape;
        shape.name = country_name;

        if (type == "Polygon" && coords.is_array())
        {
            for (const auto& ring_j : coords)
            {
                std::vector<GeoPoint> ring;
                bool touches = false;
                collect_ring(ring_j, ring, touches);
                if (touches && !ring.empty())
                {
                    shape.rings.push_back(std::move(ring));
                }
            }
        }
        else if (type == "MultiPolygon" && coords.is_array())
        {
            for (const auto& poly_j : coords)
            {
                if (!poly_j.is_array())
                {
                    continue;
                }
                for (const auto& ring_j : poly_j)
                {
                    std::vector<GeoPoint> ring;
                    bool touches = false;
                    collect_ring(ring_j, ring, touches);
                    if (touches && !ring.empty())
                    {
                        shape.rings.push_back(std::move(ring));
                    }
                }
            }
        }

        if (!shape.rings.empty())
        {
            map.shapes.push_back(std::move(shape));
        }
    }

    return map;
}
