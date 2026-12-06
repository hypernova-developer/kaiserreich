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
---

# Kaiserreich – Historischer Kartenbetrachter

Ein in C++20 entwickelter Kartenbetrachter für das Terminal, der historische europäische Grenzen aus GeoJSON-Datensätzen mithilfe des „Kitty“-Grafikprotokolls darstellt. Er umfasst kuratierte Phasen, die den Ersten Weltkrieg sowie die Grenzen der Weimarer Republik in der Nachkriegszeit abbilden.

## Überblick

* **Historische Phasen:** Der Betrachter führt durch wichtige Meilensteine ​​des Ersten Weltkriegs und endet bei der Karte der Weimarer Republik in der Nachkriegszeit (`data/world_1920.geojson`), ergänzt durch den Ausgangszustand von 1914 (`data/world_1914.geojson`).
* **Rendering und Caching:** Die benötigten GeoJSON-Karten werden vorab geladen. Ist für eine bestimmte Phase keine eigene Datei vorhanden, greift das Programm auf den Datensatz von 1914 zurück. Zudem werden die gerenderten RGBA-Puffer für jede Phase zwischengespeichert (Caching), um eine flüssige Navigation zu gewährleisten.
* **Steuerung:** Mit den Pfeiltasten (links/rechts) kann zwischen den Phasen gewechselt werden; die Taste `q` beendet das Programm.

## Projektstruktur

* `src/main.cpp`: Einstiegspunkt, Caching der GeoJSON-Phasen sowie Verarbeitung der rohen Tastatureingaben im Terminal.
* `include/ww1.hpp`: Definitionen der Phasen, Frontlinien (Polylinien) und Strukturen für definierte Zonen.
* `include/kitty_canvas.hpp`: Rasterisierung, Überprüfung der Zugehörigkeit von Punkten zu Polygonen sowie Ausgabe über das „Kitty“-Grafikprotokoll.
* `include/geojson_loader.hpp` und `include/geo_types.hpp`: Parsing von GeoJSON-Daten und Definition geometrischer Datentypen.
* `data/`: Historische GeoJSON-Datensätze mit Grenzverläufen.

## Kompilieren und Ausführen

Kompilieren Sie das Programm mit C++20-Unterstützung und aktivierter Optimierung. Führen Sie anschließend die erzeugte Binärdatei in einem „Kitty“-Terminal aus:

```bash
g++ -std=c++20 -O3 -Iinclude src/main.cpp -o kaiserreich
./kaiserreich
```
