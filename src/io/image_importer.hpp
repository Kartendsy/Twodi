// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../core/project.hpp"

#include "raylib.h"



#include <algorithm>

#include <cstdint>

#include <string>

#include <vector>



namespace image_importer {



inline int colorDistSq(Color a, Color b) {

  int dr = static_cast<int>(a.r) - static_cast<int>(b.r);

  int dg = static_cast<int>(a.g) - static_cast<int>(b.g);

  int db = static_cast<int>(a.b) - static_cast<int>(b.b);

  return dr * dr + dg * dg + db * db;

}



inline bool importImageToProject(const std::string &imagePath,

                                 ShapeProject &proj, uint8_t defaultDepth,

                                 bool autoResizeToImage, bool edgeOnly,

                                 uint8_t innerDepth, int &outImportedColors,

                                 int &outFilledCells) {

  outImportedColors = 0;

  outFilledCells = 0;



  Image img = LoadImage(imagePath.c_str());

  if (img.data == nullptr || img.width <= 0 || img.height <= 0) {

    return false;

  }



  ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);



  int targetW = proj.width;

  int targetH = proj.height;



  if (autoResizeToImage) {

    targetW = std::clamp(img.width, 4, MAX_GRID_SIZE);

    targetH = std::clamp(img.height, 4, MAX_GRID_SIZE);

  }



  if (img.width != targetW || img.height != targetH) {

    ImageResizeNN(&img, targetW, targetH);

  }



  Color *pixels = LoadImageColors(img);

  if (!pixels) {

    UnloadImage(img);

    return false;

  }



  proj.undo();

  if (proj.width != targetW || proj.height != targetH) {

    proj.resize(targetW, targetH, false);

  }



  // Kumpulkan warna unik beserta frekuensi kemunculannya

  struct ColorFreq {

    Color col;

    int count;

  };

  std::vector<ColorFreq> histogram;



  int totalPx = targetW * targetH;

  for (int i = 0; i < totalPx; ++i) {

    Color p = pixels[i];

    if (p.a < 128)

      continue;



    bool found = false;

    for (auto &entry : histogram) {

      if (entry.col.r == p.r && entry.col.g == p.g && entry.col.b == p.b) {

        entry.count++;

        found = true;

        break;

      }

    }

    if (!found) {

      histogram.push_back(ColorFreq{Color{p.r, p.g, p.b, 255}, 1});

    }

  }



  std::sort(

      histogram.begin(), histogram.end(),

      [](const ColorFreq &a, const ColorFreq &b) { return a.count > b.count; });



  int paletteUsed =

      std::min<int>(static_cast<int>(histogram.size()), PALETTE_COUNT);

  for (int i = 0; i < paletteUsed; ++i) {

    proj.palette[static_cast<size_t>(i)] =

        histogram[static_cast<size_t>(i)].col;

  }

  outImportedColors = paletteUsed;



  // Petakan setiap piksel ke indeks palet terdekat (1..PALETTE_COUNT)

  uint8_t dVal = static_cast<uint8_t>(std::clamp<int>(defaultDepth, 1, 16));

  for (int y = 0; y < targetH; ++y) {

    for (int x = 0; x < targetW; ++x) {

      Color p = pixels[y * targetW + x];

      Cell &cell = proj.cellAt(x, y);



      if (p.a < 128 || paletteUsed == 0) {

        cell.colorIdx = 0;

        cell.depth = 0;

        continue;

      }



      int bestIdx = 0;

      int bestDist = colorDistSq(p, proj.palette[0]);

      for (int i = 1; i < paletteUsed; ++i) {

        int d = colorDistSq(p, proj.palette[static_cast<size_t>(i)]);

        if (d < bestDist) {

          bestDist = d;

          bestIdx = i;

        }

      }



      cell.colorIdx = static_cast<uint8_t>(bestIdx + 1);

      cell.depth = dVal;

      ++outFilledCells;

    }

  }



  if (edgeOnly && outFilledCells > 0) {

    proj.applyEdgeOnlyDepth(dVal, innerDepth, false);

  }



  UnloadImageColors(pixels);

  UnloadImage(img);

  return true;

}



} // namespace image_importer
