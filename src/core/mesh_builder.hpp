// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "project.hpp"

#include "raylib.h"

#include "raymath.h"



#include <algorithm>

#include <cstdlib>

#include <vector>



constexpr float VOXEL_SIZE = 8.0f;



struct BuiltRaylibMesh {

  Mesh mesh{};

  bool uploaded = false;

  int triangleCount = 0;



  void destroy() {

    if (uploaded) {

      UnloadMesh(mesh);

      mesh = Mesh{};

      uploaded = false;

      triangleCount = 0;

    }

  }

};



namespace mesh_builder {



inline void emitQuadSafe(std::vector<float> &pos, std::vector<float> &norm,

                         std::vector<unsigned char> &cols, Vector3 p0,

                         Vector3 p1, Vector3 p2, Vector3 p3,

                         Vector3 expectedNormal, Color col) {

  Vector3 e1 = Vector3Subtract(p1, p0);

  Vector3 e2 = Vector3Subtract(p2, p0);

  Vector3 faceN = Vector3CrossProduct(e1, e2);



  if (Vector3DotProduct(faceN, expectedNormal) < 0.0f) {

    Vector3 tmp = p1;

    p1 = p3;

    p3 = tmp;

  }



  Vector3 pts[4] = {p0, p1, p2, p3};

  const int order[6] = {0, 1, 2, 0, 2, 3};



  for (int idx : order) {

    Vector3 p = pts[idx];

    pos.push_back(p.x);

    pos.push_back(p.y);

    pos.push_back(p.z);



    norm.push_back(expectedNormal.x);

    norm.push_back(expectedNormal.y);

    norm.push_back(expectedNormal.z);



    cols.push_back(col.r);

    cols.push_back(col.g);

    cols.push_back(col.b);

    cols.push_back(col.a);

  }

}



template <typename MatchFn, typename EmitRectFn>

inline void greedySweep2D(int width, int height, MatchFn &&matchCell,

                          EmitRectFn &&emitRect) {

  std::vector<uint8_t> visited(static_cast<size_t>(width * height), 0);



  for (int y = 0; y < height; ++y) {

    for (int x = 0; x < width; ++x) {

      size_t startIdx = static_cast<size_t>(y * width + x);

      if (visited[startIdx] || !matchCell(x, y))

        continue;



      int w = 1;

      while (x + w < width) {

        size_t nIdx = static_cast<size_t>(y * width + (x + w));

        if (visited[nIdx] || !matchCell(x + w, y))

          break;

        ++w;

      }



      int h = 1;

      while (y + h < height) {

        bool rowOk = true;

        for (int dx = 0; dx < w; ++dx) {

          size_t nIdx = static_cast<size_t>((y + h) * width + (x + dx));

          if (visited[nIdx] || !matchCell(x + dx, y + h)) {

            rowOk = false;

            break;

          }

        }

        if (!rowOk)

          break;

        ++h;

      }



      for (int dy = 0; dy < h; ++dy) {

        for (int dx = 0; dx < w; ++dx) {

          visited[static_cast<size_t>((y + dy) * width + (x + dx))] = 1;

        }

      }



      emitRect(x, y, w, h);

    }

  }

}



inline BuiltRaylibMesh buildMesh(const ShapeProject &proj,

                                 float depthScale = 1.0f) {

  BuiltRaylibMesh out{};

  std::vector<float> pos;

  std::vector<float> norm;

  std::vector<unsigned char> cols;



  float ox = -proj.width * 0.5f * VOXEL_SIZE;

  float oy = proj.height * 0.5f * VOXEL_SIZE;

  float step = VOXEL_SIZE * std::max(0.1f, depthScale);



  auto activeDepth = [&](int x, int y) -> int {

    if (!proj.isInside(x, y))

      return 0;

    const Cell &c = proj.cellAt(x, y);

    if (c.colorIdx == 0 || c.depth == 0)

      return 0;

    return static_cast<int>(c.depth);

  };



  auto activeColorIdx = [&](int x, int y) -> uint8_t {

    if (!proj.isInside(x, y))

      return 0;

    const Cell &c = proj.cellAt(x, y);

    if (c.colorIdx == 0 || c.depth == 0)

      return 0;

    return c.colorIdx;

  };



  auto paletteColor = [&](uint8_t colorIdx) -> Color {

    int idx =

        std::clamp<int>(static_cast<int>(colorIdx) - 1, 0, PALETTE_COUNT - 1);

    return proj.palette[static_cast<size_t>(idx)];

  };



  // 1. Greedy Meshing untuk muka depan (+Z) dan belakang (-Z) per kedalaman d

  for (int d = 1; d <= 16; ++d) {

    float halfExtent = static_cast<float>(d) * step * 0.5f;

    float zFront = halfExtent;

    float zBack = -halfExtent;



    for (uint8_t colIdx = 1; colIdx <= PALETTE_COUNT; ++colIdx) {

      Color col = paletteColor(colIdx);



      greedySweep2D(

          proj.width, proj.height,

          [&](int x, int y) -> bool {

            return activeDepth(x, y) == d && activeColorIdx(x, y) == colIdx;

          },

          [&](int gx, int gy, int gw, int gh) {

            float x0 = ox + static_cast<float>(gx) * VOXEL_SIZE;

            float x1 = ox + static_cast<float>(gx + gw) * VOXEL_SIZE;

            float yTop = oy - static_cast<float>(gy) * VOXEL_SIZE;

            float yBot = oy - static_cast<float>(gy + gh) * VOXEL_SIZE;



            emitQuadSafe(pos, norm, cols, Vector3{x0, yBot, zFront},

                         Vector3{x1, yBot, zFront}, Vector3{x1, yTop, zFront},

                         Vector3{x0, yTop, zFront}, Vector3{0.0f, 0.0f, 1.0f},

                         col);



            emitQuadSafe(pos, norm, cols, Vector3{x1, yBot, zBack},

                         Vector3{x0, yBot, zBack}, Vector3{x0, yTop, zBack},

                         Vector3{x1, yTop, zBack}, Vector3{0.0f, 0.0f, -1.0f},

                         col);

          });

    }

  }



  // 2. Greedy Meshing untuk dinding samping vertikal (+X dan -X) per segmen Z

  for (int d = 1; d <= 16; ++d) {

    float zOuterFront = static_cast<float>(d) * step * 0.5f;

    float zOuterBack = -zOuterFront;



    for (int dNb = 0; dNb < d; ++dNb) {

      float zInnerFront = static_cast<float>(dNb) * step * 0.5f;

      float zInnerBack = -zInnerFront;



      for (uint8_t colIdx = 1; colIdx <= PALETTE_COUNT; ++colIdx) {

        Color col = paletteColor(colIdx);



        // Sisi kanan (+X)

        greedySweep2D(

            proj.width, proj.height,

            [&](int x, int y) -> bool {

              return activeDepth(x, y) == d && activeColorIdx(x, y) == colIdx &&

                     activeDepth(x + 1, y) == dNb;

            },

            [&](int gx, int gy, int gw, int gh) {

              float xRight = ox + static_cast<float>(gx + gw) * VOXEL_SIZE;

              float yTop = oy - static_cast<float>(gy) * VOXEL_SIZE;

              float yBot = oy - static_cast<float>(gy + gh) * VOXEL_SIZE;



              if (dNb == 0) {

                emitQuadSafe(pos, norm, cols,

                             Vector3{xRight, yBot, zOuterFront},

                             Vector3{xRight, yBot, zOuterBack},

                             Vector3{xRight, yTop, zOuterBack},

                             Vector3{xRight, yTop, zOuterFront},

                             Vector3{1.0f, 0.0f, 0.0f}, col);

              } else {

                emitQuadSafe(pos, norm, cols,

                             Vector3{xRight, yBot, zOuterFront},

                             Vector3{xRight, yBot, zInnerFront},

                             Vector3{xRight, yTop, zInnerFront},

                             Vector3{xRight, yTop, zOuterFront},

                             Vector3{1.0f, 0.0f, 0.0f}, col);

                emitQuadSafe(pos, norm, cols, Vector3{xRight, yBot, zInnerBack},

                             Vector3{xRight, yBot, zOuterBack},

                             Vector3{xRight, yTop, zOuterBack},

                             Vector3{xRight, yTop, zInnerBack},

                             Vector3{1.0f, 0.0f, 0.0f}, col);

              }

            });



        // Sisi kiri (-X)

        greedySweep2D(

            proj.width, proj.height,

            [&](int x, int y) -> bool {

              return activeDepth(x, y) == d && activeColorIdx(x, y) == colIdx &&

                     activeDepth(x - 1, y) == dNb;

            },

            [&](int gx, int gy, int gw, int gh) {

              float xLeft = ox + static_cast<float>(gx) * VOXEL_SIZE;

              float yTop = oy - static_cast<float>(gy) * VOXEL_SIZE;

              float yBot = oy - static_cast<float>(gy + gh) * VOXEL_SIZE;



              if (dNb == 0) {

                emitQuadSafe(pos, norm, cols, Vector3{xLeft, yBot, zOuterBack},

                             Vector3{xLeft, yBot, zOuterFront},

                             Vector3{xLeft, yTop, zOuterFront},

                             Vector3{xLeft, yTop, zOuterBack},

                             Vector3{-1.0f, 0.0f, 0.0f}, col);

              } else {

                emitQuadSafe(pos, norm, cols, Vector3{xLeft, yBot, zInnerFront},

                             Vector3{xLeft, yBot, zOuterFront},

                             Vector3{xLeft, yTop, zOuterFront},

                             Vector3{xLeft, yTop, zInnerFront},

                             Vector3{-1.0f, 0.0f, 0.0f}, col);

                emitQuadSafe(pos, norm, cols, Vector3{xLeft, yBot, zOuterBack},

                             Vector3{xLeft, yBot, zInnerBack},

                             Vector3{xLeft, yTop, zInnerBack},

                             Vector3{xLeft, yTop, zOuterBack},

                             Vector3{-1.0f, 0.0f, 0.0f}, col);

              }

            });

      }

    }

  }



  // 3. Greedy Meshing untuk dinding horizontal (+Y dan -Y) per segmen Z

  for (int d = 1; d <= 16; ++d) {

    float zOuterFront = static_cast<float>(d) * step * 0.5f;

    float zOuterBack = -zOuterFront;



    for (int dNb = 0; dNb < d; ++dNb) {

      float zInnerFront = static_cast<float>(dNb) * step * 0.5f;

      float zInnerBack = -zInnerFront;



      for (uint8_t colIdx = 1; colIdx <= PALETTE_COUNT; ++colIdx) {

        Color col = paletteColor(colIdx);



        // Sisi atas (+Y)

        greedySweep2D(

            proj.width, proj.height,

            [&](int x, int y) -> bool {

              return activeDepth(x, y) == d && activeColorIdx(x, y) == colIdx &&

                     activeDepth(x, y - 1) == dNb;

            },

            [&](int gx, int gy, int gw, int gh) {

              float x0 = ox + static_cast<float>(gx) * VOXEL_SIZE;

              float x1 = ox + static_cast<float>(gx + gw) * VOXEL_SIZE;

              float yTop = oy - static_cast<float>(gy) * VOXEL_SIZE;



              if (dNb == 0) {

                emitQuadSafe(pos, norm, cols, Vector3{x0, yTop, zOuterFront},

                             Vector3{x1, yTop, zOuterFront},

                             Vector3{x1, yTop, zOuterBack},

                             Vector3{x0, yTop, zOuterBack},

                             Vector3{0.0f, 1.0f, 0.0f}, col);

              } else {

                emitQuadSafe(pos, norm, cols, Vector3{x0, yTop, zOuterFront},

                             Vector3{x1, yTop, zOuterFront},

                             Vector3{x1, yTop, zInnerFront},

                             Vector3{x0, yTop, zInnerFront},

                             Vector3{0.0f, 1.0f, 0.0f}, col);

                emitQuadSafe(pos, norm, cols, Vector3{x0, yTop, zInnerBack},

                             Vector3{x1, yTop, zInnerBack},

                             Vector3{x1, yTop, zOuterBack},

                             Vector3{x0, yTop, zOuterBack},

                             Vector3{0.0f, 1.0f, 0.0f}, col);

              }

            });



        // Sisi bawah (-Y)

        greedySweep2D(

            proj.width, proj.height,

            [&](int x, int y) -> bool {

              return activeDepth(x, y) == d && activeColorIdx(x, y) == colIdx &&

                     activeDepth(x, y + 1) == dNb;

            },

            [&](int gx, int gy, int gw, int gh) {

              float x0 = ox + static_cast<float>(gx) * VOXEL_SIZE;

              float x1 = ox + static_cast<float>(gx + gw) * VOXEL_SIZE;

              float yBot = oy - static_cast<float>(gy + gh) * VOXEL_SIZE;



              if (dNb == 0) {

                emitQuadSafe(pos, norm, cols, Vector3{x0, yBot, zOuterBack},

                             Vector3{x1, yBot, zOuterBack},

                             Vector3{x1, yBot, zOuterFront},

                             Vector3{x0, yBot, zOuterFront},

                             Vector3{0.0f, -1.0f, 0.0f}, col);

              } else {

                emitQuadSafe(pos, norm, cols, Vector3{x0, yBot, zInnerFront},

                             Vector3{x1, yBot, zInnerFront},

                             Vector3{x1, yBot, zOuterFront},

                             Vector3{x0, yBot, zOuterFront},

                             Vector3{0.0f, -1.0f, 0.0f}, col);

                emitQuadSafe(pos, norm, cols, Vector3{x0, yBot, zOuterBack},

                             Vector3{x1, yBot, zOuterBack},

                             Vector3{x1, yBot, zInnerBack},

                             Vector3{x0, yBot, zInnerBack},

                             Vector3{0.0f, -1.0f, 0.0f}, col);

              }

            });

      }

    }

  }



  if (pos.empty())

    return out;



  int vertexCount = static_cast<int>(pos.size() / 3);

  Mesh m{};

  m.vertexCount = vertexCount;

  m.triangleCount = vertexCount / 3;



  m.vertices = static_cast<float *>(

      MemAlloc(static_cast<unsigned int>(pos.size() * sizeof(float))));

  m.normals = static_cast<float *>(

      MemAlloc(static_cast<unsigned int>(norm.size() * sizeof(float))));

  m.colors = static_cast<unsigned char *>(

      MemAlloc(static_cast<unsigned int>(cols.size())));



  std::copy(pos.begin(), pos.end(), m.vertices);

  std::copy(norm.begin(), norm.end(), m.normals);

  std::copy(cols.begin(), cols.end(), m.colors);



  UploadMesh(&m, false);

  out.mesh = m;

  out.uploaded = true;

  out.triangleCount = m.triangleCount;

  return out;

}



} // namespace mesh_builder
