#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "geo_types.hpp"

struct GeoZone
{
    std::vector<GeoPoint> polygon;
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct FrontPolyline
{
    std::vector<GeoPoint> points;
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

struct Ww1MonthStage
{
    int year;
    int month;
    std::string label;
    std::string geojson_path;
    bool is_aftermath = false;
    std::vector<GeoZone> controlled_zones;
    std::vector<FrontPolyline> fronts;
};

inline std::vector<Ww1MonthStage> build_ww1_monthly_stages()
{
    std::vector<Ww1MonthStage> stages;

    const std::string map_1914 = "data/world_1914.geojson";
    const std::string map_1920 = "data/world_1920.geojson";

    const GeoZone west_occupied = {
        {
            {2.5, 51.1}, {3.3, 51.2}, {4.3, 51.3}, {5.4, 51.0}, {6.1, 50.4},
            {6.2, 49.6}, {5.7, 48.9}, {4.7, 48.6}, {3.6, 48.9}, {2.8, 49.6}, {2.4, 50.4}
        },
        175, 52, 52
    };

    const GeoZone east_prussia_curland = {
        {
            {21.2, 55.2}, {21.6, 55.9}, {22.5, 56.6}, {23.7, 57.1}, {24.7, 56.6},
            {24.6, 55.5}, {23.7, 54.4}, {22.6, 53.6}, {21.5, 53.8}
        },
        175, 52, 52
    };

    const GeoZone poland_lithuania = {
        {
            {21.1, 54.8}, {22.0, 55.8}, {23.6, 56.5}, {25.2, 55.9}, {26.1, 54.3},
            {25.9, 52.2}, {25.1, 50.3}, {23.4, 49.4}, {21.4, 49.7}, {20.9, 51.8}
        },
        175, 52, 52
    };

    const GeoZone brest_peak_east = {
        {
            {21.2, 54.9}, {22.4, 56.2}, {24.5, 57.4}, {27.5, 58.2}, {30.8, 58.3},
            {33.2, 56.8}, {34.1, 54.1}, {34.4, 51.2}, {33.8, 48.4}, {31.6, 46.5},
            {28.2, 46.2}, {25.0, 47.6}, {22.0, 49.2}, {21.0, 52.0}
        },
        165, 48, 48
    };

    const FrontPolyline west_1914_aug = {
        {{3.1, 50.8}, {3.8, 50.6}, {4.5, 50.5}, {5.2, 50.6}, {5.8, 50.1}, {6.1, 49.5}},
        250, 204, 21
    };

    const FrontPolyline west_trench = {
        {
            {2.5, 51.0}, {2.7, 50.5}, {2.9, 50.0}, {3.3, 49.6}, {3.9, 49.3},
            {4.6, 49.2}, {5.3, 49.1}, {5.9, 48.7}, {6.5, 48.2}, {7.1, 47.7}
        },
        250, 204, 21
    };

    const FrontPolyline west_spring_1918 = {
        {
            {2.1, 50.6}, {2.3, 50.1}, {2.8, 49.6}, {3.5, 49.2}, {4.4, 49.0},
            {5.4, 48.8}, {6.3, 48.3}, {7.1, 47.7}
        },
        250, 204, 21
    };

    const FrontPolyline east_1914_late = {
        {
            {19.8, 54.9}, {20.4, 54.1}, {20.6, 53.2}, {20.4, 52.2},
            {20.2, 51.2}, {20.6, 50.2}, {21.4, 49.4}
        },
        249, 115, 22
    };

    const FrontPolyline east_1915_late = {
        {
            {22.8, 56.7}, {23.7, 55.7}, {24.5, 54.5}, {25.1, 53.1},
            {25.5, 51.6}, {25.8, 50.1}, {25.5, 48.4}
        },
        249, 115, 22
    };

    const FrontPolyline east_1917_late = {
        {
            {24.6, 57.2}, {25.6, 56.1}, {26.6, 54.6}, {27.3, 52.8},
            {27.7, 50.7}, {27.6, 48.3}, {27.0, 45.9}
        },
        249, 115, 22
    };

    const FrontPolyline east_brest_1918 = {
        {
            {29.6, 58.2}, {30.9, 56.9}, {32.1, 55.1}, {33.1, 53.1},
            {33.9, 50.9}, {34.3, 48.6}, {32.1, 46.2}
        },
        249, 115, 22
    };

    const FrontPolyline armistice_line = {
        {{6.1, 50.5}, {6.5, 49.5}, {7.0, 48.5}, {7.5, 47.6}},
        248, 113, 113
    };

    stages.push_back({1914, 8,  "1914-08 (Aug) - Mobilization, Liege & East Prussia Clash", map_1914, false, {west_occupied}, {west_1914_aug, east_1914_late}});
    stages.push_back({1914, 9,  "1914-09 (Sep) - Marne Halt; Tannenberg & Masurian Lakes", map_1914, false, {west_occupied, east_prussia_curland}, {west_trench, east_1914_late}});
    stages.push_back({1914, 11, "1914-11 (Nov) - Trench Stabilization & Lodz Maneuvers", map_1914, false, {west_occupied, east_prussia_curland}, {west_trench, east_1914_late}});
    stages.push_back({1915, 5,  "1915-05 (May) - Gorlice-Tarnow Breakthrough", map_1914, false, {west_occupied, poland_lithuania}, {west_trench, east_1915_late}});
    stages.push_back({1915, 9,  "1915-09 (Sep) - Great Retreat & Warsaw/Courland Line", map_1914, false, {west_occupied, poland_lithuania}, {west_trench, east_1915_late}});
    stages.push_back({1916, 7,  "1916-07 (Jul) - Somme & Brusilov Attrition", map_1914, false, {west_occupied, poland_lithuania}, {west_trench, east_1915_late}});
    stages.push_back({1916, 12, "1916-12 (Dec) - Romanian Campaign & Hindenburg OHL", map_1914, false, {west_occupied, poland_lithuania}, {west_trench, east_1915_late}});
    stages.push_back({1917, 9,  "1917-09 (Sep) - Riga Advance & Russian Collapse", map_1914, false, {west_occupied, brest_peak_east}, {west_trench, east_1917_late}});
    stages.push_back({1918, 3,  "1918-03 (Mar) - Brest-Litovsk Peak in the East", map_1914, false, {west_occupied, brest_peak_east}, {west_trench, east_brest_1918}});
    stages.push_back({1918, 6,  "1918-06 (Jun) - Spring Offensives in the West", map_1914, false, {west_occupied, brest_peak_east}, {west_spring_1918, east_brest_1918}});
    stages.push_back({1918, 9,  "1918-09 (Sep) - Hundred Days Retreat", map_1914, false, {poland_lithuania}, {west_trench, east_1917_late}});
    stages.push_back({1918, 11, "1918-11 (Nov) - Armistice & End of Kaiserreich", map_1914, false, {}, {armistice_line}});

    Ww1MonthStage aftermath;
    aftermath.year = 1918;
    aftermath.month = 12;
    aftermath.geojson_path = map_1920;
    aftermath.is_aftermath = true;
    aftermath.label = "Weimar Republic & Ceded Territories (Alsace-Lorraine, Denmark, Poland, Russia)";
    stages.push_back(std::move(aftermath));

    return stages;
}
