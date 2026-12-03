// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "raylib.h"



#include <algorithm>

#include <array>

#include <cstdint>

#include <utility>

#include <vector>



constexpr int MAX_GRID_SIZE = 64;

constexpr int PALETTE_COUNT = 16;

constexpr int MAX_HISTORY_STEPS = 64;



enum class PaintMode { Color, Depth };

enum class ToolType { Brush, Eraser, Fill };



struct Cell {

  uint8_t colorIdx = 0; // 0 = kosong, 1..=16 = indeks palet

  uint8_t depth = 0;    // 0 = tidak diekstrusi, 1..=16 = ketebalan sumbu Z



  bool operator==(const Cell &other) const {

    return colorIdx == other.colorIdx && depth == other.depth;

  }

  bool operator!=(const Cell &other) const { return !(*this == other); }

};



struct HistoryStack {

  std::vector<std::vector<Cell>> undoStates;

  std::vector<std::vector<Cell>> redoStates;



  void clear() {

    undoStates.clear();

    redoStates.clear();

  }



  bool canUndo() const { return !undoStates.empty(); }

  bool canRedo() const { return !redoStates.empty(); }



  void pushUndo(const std::vector<Cell> &snapshot) {

    if (undoStates.size() >= MAX_HISTORY_STEPS) {

      undoStates.erase(undoStates.begin());

    }

    undoStates.push_back(snapshot);

    redoStates.clear();

  }

};



struct ShapeProject {

  int width = 32;

  int height = 32;

  std::array<Color, PALETTE_COUNT> palette{};

  std::vector<Cell> cells;



  HistoryStack history;

  bool strokeActive = false;

  std::vector<Cell> strokeStartCells;



  ShapeProject(int w, int h) {

    palette = {

        Color{0x1e, 0x1e, 0x2e, 0xff}, Color{0xf3, 0x8b, 0xa8, 0xff},

        Color{0xfa, 0xb3, 0x87, 0xff}, Color{0xf9, 0xe2, 0xaf, 0xff},

        Color{0xa6, 0xe3, 0xa1, 0xff}, Color{0x94, 0xe2, 0xd5, 0xff},

        Color{0x89, 0xdc, 0xeb, 0xff}, Color{0x74, 0xc7, 0xec, 0xff},

        Color{0x89, 0xb4, 0xfa, 0xff}, Color{0xb4, 0xbe, 0xfe, 0xff},

        Color{0xcb, 0xa6, 0xf7, 0xff}, Color{0xeb, 0xa0, 0xac, 0xff},

        Color{0xcd, 0xd6, 0xf4, 0xff}, Color{0xa6, 0xad, 0xc8, 0xff},

        Color{0x58, 0x5b, 0x70, 0xff}, Color{0x11, 0x11, 0x1b, 0xff},

    };

    resize(w, h, false);

  }



  void resize(int w, int h, bool keepHistory = true) {

    if (keepHistory && !cells.empty()) {

      history.pushUndo(cells);

    } else {

      history.clear();

    }

    strokeActive = false;

    strokeStartCells.clear();



    width = std::clamp(w, 1, MAX_GRID_SIZE);

    height = std::clamp(h, 1, MAX_GRID_SIZE);

    cells.assign(static_cast<size_t>(width * height), Cell{});

  }



  void beginStroke() {

    if (!strokeActive) {

      strokeActive = true;

      strokeStartCells = cells;

    }

  }



  void endStroke() {

    if (!strokeActive)

      return;

    strokeActive = false;

    if (cells != strokeStartCells) {

      history.pushUndo(strokeStartCells);

    }

    strokeStartCells.clear();

  }



  bool canUndo() const { return history.canUndo(); }

  bool canRedo() const { return history.canRedo(); }



  bool undo() {

    endStroke();

    if (!history.canUndo())

      return false;

    history.redoStates.push_back(cells);

    cells = history.undoStates.back();

    history.undoStates.pop_back();

    return true;

  }



  bool redo() {

    endStroke();

    if (!history.canRedo())

      return false;

    history.undoStates.push_back(cells);

    cells = history.redoStates.back();

    history.redoStates.pop_back();

    return true;

  }



  int index(int x, int y) const { return y * width + x; }



  bool isInside(int x, int y) const {

    return x >= 0 && y >= 0 && x < width && y < height;

  }



  const Cell &cellAt(int x, int y) const {

    return cells[static_cast<size_t>(index(x, y))];

  }



  Cell &cellAt(int x, int y) { return cells[static_cast<size_t>(index(x, y))]; }



  bool isEdgeCell(int x, int y) const {

    if (!isInside(x, y))

      return false;

    const Cell &cur = cellAt(x, y);

    if (cur.colorIdx == 0)

      return false;



    if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {

      return true;

    }



    const int dx[4] = {1, -1, 0, 0};

    const int dy[4] = {0, 0, 1, -1};

    for (int i = 0; i < 4; ++i) {

      const Cell &nb = cellAt(x + dx[i], y + dy[i]);

      if (nb.colorIdx == 0 || nb.depth == 0) {

        return true;

      }

    }

    return false;

  }



  void applyEdgeOnlyDepth(uint8_t edgeDepth, uint8_t innerDepth = 1,

                          bool recordSnapshot = true) {

    std::vector<Cell> before;

    if (recordSnapshot && !strokeActive) {

      before = cells;

    }



    uint8_t eDepth = std::clamp<uint8_t>(edgeDepth, 1, 16);

    uint8_t iDepth = std::clamp<uint8_t>(innerDepth, 1, eDepth);



    std::vector<uint8_t> edgeMask(static_cast<size_t>(width * height), 0);

    for (int y = 0; y < height; ++y) {

      for (int x = 0; x < width; ++x) {

        if (isEdgeCell(x, y)) {

          edgeMask[static_cast<size_t>(index(x, y))] = 1;

        }

      }

    }



    for (int y = 0; y < height; ++y) {

      for (int x = 0; x < width; ++x) {

        Cell &c = cellAt(x, y);

        if (c.colorIdx == 0)

          continue;

        bool edge = edgeMask[static_cast<size_t>(index(x, y))] != 0;

        c.depth = edge ? eDepth : iDepth;

      }

    }



    if (recordSnapshot && !strokeActive && cells != before) {

      history.pushUndo(before);

    }

  }



  void applyTool(int x, int y, ToolType tool, PaintMode mode, uint8_t color,

                 uint8_t depth, bool edgeOnlyOnPaint, uint8_t innerDepth = 1) {

    if (!isInside(x, y))

      return;

    Cell &c = cellAt(x, y);



    if (tool == ToolType::Eraser) {

      c = Cell{};

      if (edgeOnlyOnPaint) {

        applyEdgeOnlyDepth(depth > 0 ? depth : 4, innerDepth, false);

      }

      return;

    }



    if (tool == ToolType::Brush) {

      if (mode == PaintMode::Color) {

        c.colorIdx = std::clamp<uint8_t>(color, 1, PALETTE_COUNT);

        if (c.depth == 0)

          c.depth = std::max<uint8_t>(depth, 1);

      } else {

        c.depth = depth;

        if (depth > 0 && c.colorIdx == 0) {

          c.colorIdx = std::clamp<uint8_t>(color, 1, PALETTE_COUNT);

        }

      }

      if (edgeOnlyOnPaint) {

        applyEdgeOnlyDepth(std::max<uint8_t>(depth, 1), innerDepth, false);

      }

      return;

    }



    if (tool == ToolType::Fill) {

      std::vector<Cell> before = cells;

      uint8_t target = c.colorIdx;

      uint8_t replColor = std::clamp<uint8_t>(color, 1, PALETTE_COUNT);

      if (mode == PaintMode::Color && target == replColor)

        return;



      std::vector<std::pair<int, int>> stack = {{x, y}};

      std::vector<uint8_t> visited(static_cast<size_t>(width * height), 0);



      while (!stack.empty()) {

        auto [cx, cy] = stack.back();

        stack.pop_back();

        if (!isInside(cx, cy))

          continue;

        size_t idx = static_cast<size_t>(index(cx, cy));

        if (visited[idx] || cells[idx].colorIdx != target)

          continue;

        visited[idx] = 1;



        if (mode == PaintMode::Color) {

          cells[idx].colorIdx = replColor;

          if (cells[idx].depth == 0)

            cells[idx].depth = std::max<uint8_t>(depth, 1);

        } else {

          cells[idx].depth = depth;

          if (depth > 0 && cells[idx].colorIdx == 0) {

            cells[idx].colorIdx = replColor;

          }

        }



        stack.emplace_back(cx + 1, cy);

        stack.emplace_back(cx - 1, cy);

        stack.emplace_back(cx, cy + 1);

        stack.emplace_back(cx, cy - 1);

      }



      if (edgeOnlyOnPaint) {

        applyEdgeOnlyDepth(std::max<uint8_t>(depth, 1), innerDepth, false);

      }



      if (!strokeActive && cells != before) {

        history.pushUndo(before);

      }

    }

  }

};
