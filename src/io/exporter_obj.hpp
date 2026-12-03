// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../core/mesh_builder.hpp"

#include "../core/project.hpp"

#include "raylib.h"

#include "raymath.h"



#include <algorithm>

#include <array>

#include <cstdio>

#include <fstream>

#include <iomanip>

#include <string>

#include <vector>



namespace exporter_obj {



struct ObjVertex {

  float x, y, z;

};



struct ObjNormal {

  float x, y, z;

};



struct ObjFace {

  int v0, v1, v2;

  int nIdx;

};



struct MaterialGroup {

  std::vector<ObjFace> faces;

};



inline std::string basenameOnly(const std::string &path) {

  size_t pos = path.find_last_of("/\\");

  if (pos == std::string::npos)

    return path;

  return path.substr(pos + 1);

}



inline std::string replaceExtension(const std::string &path,

                                    const std::string &newExt) {

  size_t slash = path.find_last_of("/\\");

  size_t dot = path.find_last_of('.');

  if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) {

    return path.substr(0, dot) + newExt;

  }

  return path + newExt;

}



inline void appendQuadCCW(std::vector<ObjVertex> &vertices,

                          std::vector<ObjNormal> &normals, MaterialGroup &group,

                          Vector3 p0, Vector3 p1, Vector3 p2, Vector3 p3,

                          Vector3 expectedNormal, float scaleMul) {

  Vector3 e1 = Vector3Subtract(p1, p0);

  Vector3 e2 = Vector3Subtract(p2, p0);

  Vector3 faceN = Vector3CrossProduct(e1, e2);



  if (Vector3DotProduct(faceN, expectedNormal) < 0.0f) {

    Vector3 tmp = p1;

    p1 = p3;

    p3 = tmp;

  }



  int baseV = static_cast<int>(vertices.size()) + 1;

  vertices.push_back(

      ObjVertex{p0.x * scaleMul, p0.y * scaleMul, p0.z * scaleMul});

  vertices.push_back(

      ObjVertex{p1.x * scaleMul, p1.y * scaleMul, p1.z * scaleMul});

  vertices.push_back(

      ObjVertex{p2.x * scaleMul, p2.y * scaleMul, p2.z * scaleMul});

  vertices.push_back(

      ObjVertex{p3.x * scaleMul, p3.y * scaleMul, p3.z * scaleMul});



  normals.push_back(

      ObjNormal{expectedNormal.x, expectedNormal.y, expectedNormal.z});

  int nIdx = static_cast<int>(normals.size());



  group.faces.push_back(ObjFace{baseV + 0, baseV + 1, baseV + 2, nIdx});

  group.faces.push_back(ObjFace{baseV + 0, baseV + 2, baseV + 3, nIdx});

}



inline bool exportProject(const std::string &objPath, const ShapeProject &proj,

                          float depthScale = 1.0f,

                          float exportScale = 1.0f / VOXEL_SIZE,

                          int *outTriangleCount = nullptr) {

  std::string mtlPath = replaceExtension(objPath, ".mtl");

  std::string mtlFileName = basenameOnly(mtlPath);



  std::ofstream mtlOut(mtlPath);

  if (!mtlOut.is_open())

    return false;



  mtlOut << "# Kenney Shape C++ Material Library\n\n";

  mtlOut << std::fixed << std::setprecision(4);

  for (int i = 0; i < PALETTE_COUNT; ++i) {

    Color c = proj.palette[static_cast<size_t>(i)];

    float r = static_cast<float>(c.r) / 255.0f;

    float g = static_cast<float>(c.g) / 255.0f;

    float b = static_cast<float>(c.b) / 255.0f;



    mtlOut << "newmtl mat_col_" << (i + 1) << "\n";

    mtlOut << "Ka " << (r * 0.25f) << " " << (g * 0.25f) << " " << (b * 0.25f)

           << "\n";

    mtlOut << "Kd " << r << " " << g << " " << b << "\n";

    mtlOut << "Ks 0.0500 0.0500 0.0500\n";

    mtlOut << "Ns 32.0000\n";

    mtlOut << "d 1.0000\n";

    mtlOut << "illum 2\n\n";

  }

  mtlOut.close();



  std::vector<ObjVertex> vertices;

  std::vector<ObjNormal> normals;

  std::array<MaterialGroup, PALETTE_COUNT> groups{};



  float ox = -proj.width * 0.5f * VOXEL_SIZE;

  float oy = proj.height * 0.5f * VOXEL_SIZE;

  float step = VOXEL_SIZE * std::max(0.1f, depthScale);

  float sMul = std::max(0.0001f, exportScale);



  auto activeDepth = [&](int x, int y) -> int {

    if (!proj.isInside(x, y))

      return 0;

    const Cell &c = proj.cellAt(x, y);

    if (c.colorIdx == 0 || c.depth == 0)

      return 0;

    return static_cast<int>(c.depth);

  };



  for (int y = 0; y < proj.height; ++y) {

    for (int x = 0; x < proj.width; ++x) {

      int d = activeDepth(x, y);

      if (d <= 0)

        continue;



      const Cell &c = proj.cellAt(x, y);

      int palIdx = std::clamp<int>(static_cast<int>(c.colorIdx) - 1, 0,

                                   PALETTE_COUNT - 1);

      MaterialGroup &grp = groups[static_cast<size_t>(palIdx)];



      float x0 = ox + static_cast<float>(x) * VOXEL_SIZE;

      float x1 = ox + static_cast<float>(x + 1) * VOXEL_SIZE;

      float yTop = oy - static_cast<float>(y) * VOXEL_SIZE;

      float yBot = oy - static_cast<float>(y + 1) * VOXEL_SIZE;



      float halfExtent = static_cast<float>(d) * step * 0.5f;

      float zFront = halfExtent;

      float zBack = -halfExtent;



      appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, zFront},

                    Vector3{x1, yBot, zFront}, Vector3{x1, yTop, zFront},

                    Vector3{x0, yTop, zFront}, Vector3{0.0f, 0.0f, 1.0f}, sMul);



      appendQuadCCW(vertices, normals, grp, Vector3{x1, yBot, zBack},

                    Vector3{x0, yBot, zBack}, Vector3{x0, yTop, zBack},

                    Vector3{x1, yTop, zBack}, Vector3{0.0f, 0.0f, -1.0f}, sMul);



      int dRight = activeDepth(x + 1, y);

      if (dRight < d) {

        if (dRight == 0) {

          appendQuadCCW(vertices, normals, grp, Vector3{x1, yBot, zFront},

                        Vector3{x1, yBot, zBack}, Vector3{x1, yTop, zBack},

                        Vector3{x1, yTop, zFront}, Vector3{1.0f, 0.0f, 0.0f},

                        sMul);

        } else {

          float nbHalf = static_cast<float>(dRight) * step * 0.5f;

          appendQuadCCW(vertices, normals, grp, Vector3{x1, yBot, zFront},

                        Vector3{x1, yBot, nbHalf}, Vector3{x1, yTop, nbHalf},

                        Vector3{x1, yTop, zFront}, Vector3{1.0f, 0.0f, 0.0f},

                        sMul);

          appendQuadCCW(vertices, normals, grp, Vector3{x1, yBot, -nbHalf},

                        Vector3{x1, yBot, zBack}, Vector3{x1, yTop, zBack},

                        Vector3{x1, yTop, -nbHalf}, Vector3{1.0f, 0.0f, 0.0f},

                        sMul);

        }

      }



      int dLeft = activeDepth(x - 1, y);

      if (dLeft < d) {

        if (dLeft == 0) {

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, zBack},

                        Vector3{x0, yBot, zFront}, Vector3{x0, yTop, zFront},

                        Vector3{x0, yTop, zBack}, Vector3{-1.0f, 0.0f, 0.0f},

                        sMul);

        } else {

          float nbHalf = static_cast<float>(dLeft) * step * 0.5f;

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, nbHalf},

                        Vector3{x0, yBot, zFront}, Vector3{x0, yTop, zFront},

                        Vector3{x0, yTop, nbHalf}, Vector3{-1.0f, 0.0f, 0.0f},

                        sMul);

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, zBack},

                        Vector3{x0, yBot, -nbHalf}, Vector3{x0, yTop, -nbHalf},

                        Vector3{x0, yTop, zBack}, Vector3{-1.0f, 0.0f, 0.0f},

                        sMul);

        }

      }



      int dUp = activeDepth(x, y - 1);

      if (dUp < d) {

        if (dUp == 0) {

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yTop, zFront},

                        Vector3{x1, yTop, zFront}, Vector3{x1, yTop, zBack},

                        Vector3{x0, yTop, zBack}, Vector3{0.0f, 1.0f, 0.0f},

                        sMul);

        } else {

          float nbHalf = static_cast<float>(dUp) * step * 0.5f;

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yTop, zFront},

                        Vector3{x1, yTop, zFront}, Vector3{x1, yTop, nbHalf},

                        Vector3{x0, yTop, nbHalf}, Vector3{0.0f, 1.0f, 0.0f},

                        sMul);

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yTop, -nbHalf},

                        Vector3{x1, yTop, -nbHalf}, Vector3{x1, yTop, zBack},

                        Vector3{x0, yTop, zBack}, Vector3{0.0f, 1.0f, 0.0f},

                        sMul);

        }

      }



      int dDown = activeDepth(x, y + 1);

      if (dDown < d) {

        if (dDown == 0) {

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, zBack},

                        Vector3{x1, yBot, zBack}, Vector3{x1, yBot, zFront},

                        Vector3{x0, yBot, zFront}, Vector3{0.0f, -1.0f, 0.0f},

                        sMul);

        } else {

          float nbHalf = static_cast<float>(dDown) * step * 0.5f;

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, nbHalf},

                        Vector3{x1, yBot, nbHalf}, Vector3{x1, yBot, zFront},

                        Vector3{x0, yBot, zFront}, Vector3{0.0f, -1.0f, 0.0f},

                        sMul);

          appendQuadCCW(vertices, normals, grp, Vector3{x0, yBot, zBack},

                        Vector3{x1, yBot, zBack}, Vector3{x1, yBot, -nbHalf},

                        Vector3{x0, yBot, -nbHalf}, Vector3{0.0f, -1.0f, 0.0f},

                        sMul);

        }

      }

    }

  }



  std::ofstream objOut(objPath);

  if (!objOut.is_open())

    return false;



  objOut << "# Kenney Shape C++ Wavefront OBJ Export\n";

  objOut << "mtllib " << mtlFileName << "\n";

  objOut << "o KenneyShapeMesh\n\n";



  objOut << std::fixed << std::setprecision(4);

  for (const ObjVertex &v : vertices) {

    objOut << "v " << v.x << " " << v.y << " " << v.z << "\n";

  }

  objOut << "\n";



  for (const ObjNormal &n : normals) {

    objOut << "vn " << n.x << " " << n.y << " " << n.z << "\n";

  }

  objOut << "\n";



  int totalTris = 0;

  for (int i = 0; i < PALETTE_COUNT; ++i) {

    const MaterialGroup &grp = groups[static_cast<size_t>(i)];

    if (grp.faces.empty())

      continue;



    objOut << "usemtl mat_col_" << (i + 1) << "\n";

    for (const ObjFace &f : grp.faces) {

      objOut << "f " << f.v0 << "//" << f.nIdx << " " << f.v1 << "//" << f.nIdx

             << " " << f.v2 << "//" << f.nIdx << "\n";

      ++totalTris;

    }

    objOut << "\n";

  }



  objOut.close();

  if (outTriangleCount) {

    *outTriangleCount = totalTris;

  }

  return true;

}



} // namespace exporter_obj
