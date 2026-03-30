# TP1 — OSM Data Explorer with GDAL

**Course:** Positioning Systems — Techniques and Applications
**Professor:** Frédéric Lassabe
**University:** UFR STGI

---

![Project Overview](assets/overview.png)

---

## Overview

A C++ command-line tool that parses **OpenStreetMap (OSM)** geographic data files using the **GDAL/OGR** library. The program opens an OSM file, iterates through all its vector layers, and prints each feature's geometry in **WKT (Well-Known Text)** format to standard output.

---

## Pipeline

![GDAL Pipeline](assets/pipeline.png)

---

## Features

- Opens any `.osm` vector file via GDAL
- Reports the total number of layers found in the dataset
- Iterates over every feature in every layer
- Exports geometries to **WKT** format for inspection
- Handles missing or unreadable geometries gracefully

---

## Tech Stack

| Technology | Purpose |
|---|---|
| C++17 | Core language |
| GDAL / OGR | Geospatial data I/O |
| OpenStreetMap (.osm) | Input data format |

---

## Project Structure

```
tp-gdal-1/
├── main.cpp              # Entry point — layer/feature iteration & WKT output
├── routes-belfort.osm    # Sample OSM dataset (Belfort road network)
└── assets/
    ├── overview.png      # Project overview diagram
    └── pipeline.png      # GDAL pipeline diagram
```

---

## Build & Run

### Prerequisites

- GDAL development libraries installed (`libgdal-dev` on Ubuntu/Debian)
- A C++17-compatible compiler (`g++`, `clang++`)

### Compile

```bash
g++ -std=c++17 -o tp1 main.cpp $(gdal-config --cflags --libs)
```

### Run

```bash
./tp1 routes-belfort.osm
```

### Expected Output

```
Opened file: routes-belfort.osm
Number of layers: 5

=== Layer 0: points ===
POINT (6.8654 47.6412)
...

=== Layer 1: lines ===
LINESTRING (6.8654 47.6412, 6.8662 47.6415, ...)
...
```

---

## Key Concepts

- **GDALAllRegister()** — registers all GDAL/OGR drivers at startup
- **GDALOpenEx()** — opens the OSM file as a vector dataset
- **OGRLayer / OGRFeature** — abstractions for iterating geographic features
- **exportToWkt()** — serializes geometry to human-readable WKT format
- **USE_CUSTOM_INDEXING=NO** — disables OSM spatial indexing for raw file access

---

## Dataset

`routes-belfort.osm` contains the road network and geographic features of **Belfort, France**, exported from OpenStreetMap.

---

## License

Academic project — UFR STGI. Not intended for production use.
