// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../core/project.hpp"

#include "raylib.h"



#include <algorithm>

#include <cctype>

#include <fstream>

#include <sstream>

#include <string>



namespace palette_gpl {



inline std::string trim(const std::string &s) {

  size_t start = 0;

  while (start < s.size() &&

         std::isspace(static_cast<unsigned char>(s[start]))) {

    ++start;

  }

  size_t end = s.size();

  while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {

    --end;

  }

  return s.substr(start, end - start);

}



inline bool loadIntoProject(const std::string &filePath, ShapeProject &proj,

                            int &importedCount) {

  std::ifstream in(filePath);

  if (!in.is_open())

    return false;



  importedCount = 0;

  std::string line;

  bool firstLineChecked = false;



  while (std::getline(in, line)) {

    std::string t = trim(line);

    if (t.empty() || t[0] == '#')

      continue;



    if (!firstLineChecked) {

      firstLineChecked = true;

      if (t.rfind("GIMP Palette", 0) == 0) {

        continue;

      }

    }



    if (t.rfind("Name:", 0) == 0 || t.rfind("Columns:", 0) == 0 ||

        t.rfind("Channels:", 0) == 0) {

      continue;

    }



    std::istringstream iss(t);

    int r = 0, g = 0, b = 0;

    if (!(iss >> r >> g >> b))

      continue;



    if (importedCount < PALETTE_COUNT) {

      proj.palette[static_cast<size_t>(importedCount)] =

          Color{static_cast<unsigned char>(std::clamp(r, 0, 255)),

                static_cast<unsigned char>(std::clamp(g, 0, 255)),

                static_cast<unsigned char>(std::clamp(b, 0, 255)), 255};

      ++importedCount;

    }

  }



  return importedCount > 0;

}



inline bool saveFromProject(const std::string &filePath,

                            const ShapeProject &proj,

                            const std::string &name = "KenneyShapePalette") {

  std::ofstream out(filePath);

  if (!out.is_open())

    return false;



  out << "GIMP Palette\n";

  out << "Name: " << name << "\n";

  out << "Columns: 8\n";

  out << "#\n";



  for (int i = 0; i < PALETTE_COUNT; ++i) {

    Color c = proj.palette[static_cast<size_t>(i)];

    out << static_cast<int>(c.r) << " " << static_cast<int>(c.g) << " "

        << static_cast<int>(c.b) << " Color_" << (i + 1) << "\n";

  }



  return true;

}



} // namespace palette_gpl
