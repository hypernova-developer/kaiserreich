#pragma once

#include <string>
#include <vector>

struct GeoPoint
{
    double lon = 0.0;
    double lat = 0.0;
};

struct CountryShape
{
    std::string name;
    std::vector<std::vector<GeoPoint>> rings;
};

struct EuropeMap
{
    int year = 0;
    std::vector<CountryShape> shapes;
};

struct TimelineStage
{
    int year = 0;
    std::string title;
    std::string geojson_path;
};
