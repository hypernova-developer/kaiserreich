# Kaiserreich Historical Map Viewer

A C++20 terminal map viewer that renders historical European borders from GeoJSON datasets using the Kitty graphics protocol, featuring curated stages for World War I and the post-war Weimar Republic boundary view.

## Overview

* **Historical Stages:** Steps through key World War I milestones and concludes with the post-war Weimar Republic map stage (`data/world_1920.geojson`) alongside the `data/world_1914.geojson` baseline.
* **Rendering and Caching:** Pre-loads required GeoJSON maps, falls back to the 1914 dataset when a stage-specific file is unavailable, and caches rendered RGBA buffers per stage for responsive navigation.
* **Controls:** Use the Left and Right arrow keys to move between stages and press `q` to exit.

## Project Structure

* `src/main.cpp`: Entry point, GeoJSON stage caching, and raw terminal keyboard input handling.
* `include/ww1.hpp`: Stage definitions, front polylines, and controlled zone structures.
* `include/kitty_canvas.hpp`: Rasterization, polygon containment checks, and Kitty graphics protocol output.
* `include/geojson_loader.hpp` and `include/geo_types.hpp`: GeoJSON parsing and geometric data types.
* `data/`: Historical GeoJSON boundary datasets.

## Build and Run

Compile with C++20 support and optimization enabled, then execute the binary inside a Kitty terminal:

```bash
g++ -std=c++20 -O3 -Iinclude src/main.cpp -o kaiserreich
./kaiserreich
```
