// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../core/mesh_builder.hpp"

#include "../core/project.hpp"

#include "raylib.h"

#include "raymath.h"



extern "C" {

#include "../../libs/tinygltf/tiny_gltf_v3.h"

}



#include <algorithm>

#include <cstdint>

#include <cstring>

#include <string>

#include <vector>



namespace exporter_gltf {



struct GltfVertex {

  float x, y, z;

  float nx, ny, nz;

  float r, g, b, a;

};



inline void appendQuadGltf(std::vector<GltfVertex> &verts,

                           std::vector<uint32_t> &indices, Vector3 p0,

                           Vector3 p1, Vector3 p2, Vector3 p3,

                           Vector3 expectedNormal, Color col, float scaleMul) {

  Vector3 e1 = Vector3Subtract(p1, p0);

  Vector3 e2 = Vector3Subtract(p2, p0);

  Vector3 faceN = Vector3CrossProduct(e1, e2);



  if (Vector3DotProduct(faceN, expectedNormal) < 0.0f) {

    Vector3 tmp = p1;

    p1 = p3;

    p3 = tmp;

  }



  float cr = static_cast<float>(col.r) / 255.0f;

  float cg = static_cast<float>(col.g) / 255.0f;

  float cb = static_cast<float>(col.b) / 255.0f;

  float ca = static_cast<float>(col.a) / 255.0f;



  Vector3 pts[4] = {p0, p1, p2, p3};

  uint32_t base = static_cast<uint32_t>(verts.size());



  for (int i = 0; i < 4; ++i) {

    verts.push_back(GltfVertex{

        pts[i].x * scaleMul, pts[i].y * scaleMul, pts[i].z * scaleMul,

        expectedNormal.x, expectedNormal.y, expectedNormal.z, cr, cg, cb, ca});

  }



  indices.push_back(base + 0);

  indices.push_back(base + 1);

  indices.push_back(base + 2);

  indices.push_back(base + 0);

  indices.push_back(base + 2);

  indices.push_back(base + 3);

}



inline bool buildGeometry(const ShapeProject &proj, float depthScale,

                          float exportScale, std::vector<GltfVertex> &outVerts,

                          std::vector<uint32_t> &outIndices, float &minX,

                          float &minY, float &minZ, float &maxX, float &maxY,

                          float &maxZ) {

  outVerts.clear();

  outIndices.clear();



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

      Color col = proj.palette[static_cast<size_t>(std::clamp<int>(

          static_cast<int>(c.colorIdx) - 1, 0, PALETTE_COUNT - 1))];



      float x0 = ox + static_cast<float>(x) * VOXEL_SIZE;

      float x1 = ox + static_cast<float>(x + 1) * VOXEL_SIZE;

      float yTop = oy - static_cast<float>(y) * VOXEL_SIZE;

      float yBot = oy - static_cast<float>(y + 1) * VOXEL_SIZE;



      float halfExtent = static_cast<float>(d) * step * 0.5f;

      float zFront = halfExtent;

      float zBack = -halfExtent;



      appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, zFront},

                     Vector3{x1, yBot, zFront}, Vector3{x1, yTop, zFront},

                     Vector3{x0, yTop, zFront}, Vector3{0.0f, 0.0f, 1.0f}, col,

                     sMul);



      appendQuadGltf(outVerts, outIndices, Vector3{x1, yBot, zBack},

                     Vector3{x0, yBot, zBack}, Vector3{x0, yTop, zBack},

                     Vector3{x1, yTop, zBack}, Vector3{0.0f, 0.0f, -1.0f}, col,

                     sMul);



      int dRight = activeDepth(x + 1, y);

      if (dRight < d) {

        if (dRight == 0) {

          appendQuadGltf(outVerts, outIndices, Vector3{x1, yBot, zFront},

                         Vector3{x1, yBot, zBack}, Vector3{x1, yTop, zBack},

                         Vector3{x1, yTop, zFront}, Vector3{1.0f, 0.0f, 0.0f},

                         col, sMul);

        } else {

          float nbHalf = static_cast<float>(dRight) * step * 0.5f;

          appendQuadGltf(outVerts, outIndices, Vector3{x1, yBot, zFront},

                         Vector3{x1, yBot, nbHalf}, Vector3{x1, yTop, nbHalf},

                         Vector3{x1, yTop, zFront}, Vector3{1.0f, 0.0f, 0.0f},

                         col, sMul);

          appendQuadGltf(outVerts, outIndices, Vector3{x1, yBot, -nbHalf},

                         Vector3{x1, yBot, zBack}, Vector3{x1, yTop, zBack},

                         Vector3{x1, yTop, -nbHalf}, Vector3{1.0f, 0.0f, 0.0f},

                         col, sMul);

        }

      }



      int dLeft = activeDepth(x - 1, y);

      if (dLeft < d) {

        if (dLeft == 0) {

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, zBack},

                         Vector3{x0, yBot, zFront}, Vector3{x0, yTop, zFront},

                         Vector3{x0, yTop, zBack}, Vector3{-1.0f, 0.0f, 0.0f},

                         col, sMul);

        } else {

          float nbHalf = static_cast<float>(dLeft) * step * 0.5f;

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, nbHalf},

                         Vector3{x0, yBot, zFront}, Vector3{x0, yTop, zFront},

                         Vector3{x0, yTop, nbHalf}, Vector3{-1.0f, 0.0f, 0.0f},

                         col, sMul);

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, zBack},

                         Vector3{x0, yBot, -nbHalf}, Vector3{x0, yTop, -nbHalf},

                         Vector3{x0, yTop, zBack}, Vector3{-1.0f, 0.0f, 0.0f},

                         col, sMul);

        }

      }



      int dUp = activeDepth(x, y - 1);

      if (dUp < d) {

        if (dUp == 0) {

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yTop, zFront},

                         Vector3{x1, yTop, zFront}, Vector3{x1, yTop, zBack},

                         Vector3{x0, yTop, zBack}, Vector3{0.0f, 1.0f, 0.0f},

                         col, sMul);

        } else {

          float nbHalf = static_cast<float>(dUp) * step * 0.5f;

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yTop, zFront},

                         Vector3{x1, yTop, zFront}, Vector3{x1, yTop, nbHalf},

                         Vector3{x0, yTop, nbHalf}, Vector3{0.0f, 1.0f, 0.0f},

                         col, sMul);

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yTop, -nbHalf},

                         Vector3{x1, yTop, -nbHalf}, Vector3{x1, yTop, zBack},

                         Vector3{x0, yTop, zBack}, Vector3{0.0f, 1.0f, 0.0f},

                         col, sMul);

        }

      }



      int dDown = activeDepth(x, y + 1);

      if (dDown < d) {

        if (dDown == 0) {

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, zBack},

                         Vector3{x1, yBot, zBack}, Vector3{x1, yBot, zFront},

                         Vector3{x0, yBot, zFront}, Vector3{0.0f, -1.0f, 0.0f},

                         col, sMul);

        } else {

          float nbHalf = static_cast<float>(dDown) * step * 0.5f;

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, nbHalf},

                         Vector3{x1, yBot, nbHalf}, Vector3{x1, yBot, zFront},

                         Vector3{x0, yBot, zFront}, Vector3{0.0f, -1.0f, 0.0f},

                         col, sMul);

          appendQuadGltf(outVerts, outIndices, Vector3{x0, yBot, zBack},

                         Vector3{x1, yBot, zBack}, Vector3{x1, yBot, -nbHalf},

                         Vector3{x0, yBot, -nbHalf}, Vector3{0.0f, -1.0f, 0.0f},

                         col, sMul);

        }

      }

    }

  }



  if (outVerts.empty() || outIndices.empty())

    return false;



  minX = maxX = outVerts[0].x;

  minY = maxY = outVerts[0].y;

  minZ = maxZ = outVerts[0].z;

  for (const auto &v : outVerts) {

    minX = std::min(minX, v.x);

    minY = std::min(minY, v.y);

    minZ = std::min(minZ, v.z);

    maxX = std::max(maxX, v.x);

    maxY = std::max(maxY, v.y);

    maxZ = std::max(maxZ, v.z);

  }

  return true;

}



inline bool writeModelFile(const std::string &filePath,

                           const ShapeProject &proj, float depthScale,

                           float exportScale, bool isBinary,

                           int *outTriangleCount) {

  std::vector<GltfVertex> verts;

  std::vector<uint32_t> indices;

  float minX = 0, minY = 0, minZ = 0, maxX = 0, maxY = 0, maxZ = 0;



  if (!buildGeometry(proj, depthScale, exportScale, verts, indices, minX, minY,

                     minZ, maxX, maxY, maxZ)) {

    return false;

  }



  std::vector<float> posData, normData, colData;

  posData.reserve(verts.size() * 3);

  normData.reserve(verts.size() * 3);

  colData.reserve(verts.size() * 4);



  for (const auto &v : verts) {

    posData.push_back(v.x);

    posData.push_back(v.y);

    posData.push_back(v.z);

    normData.push_back(v.nx);

    normData.push_back(v.ny);

    normData.push_back(v.nz);

    colData.push_back(v.r);

    colData.push_back(v.g);

    colData.push_back(v.b);

    colData.push_back(v.a);

  }



  std::vector<uint8_t> bin;

  auto appendBytes = [&](const void *data, size_t bytes) -> size_t {

    while ((bin.size() % 4u) != 0u)

      bin.push_back(0);

    size_t offset = bin.size();

    bin.resize(offset + bytes);

    std::memcpy(bin.data() + offset, data, bytes);

    return offset;

  };



  size_t posOff = appendBytes(posData.data(), posData.size() * sizeof(float));

  size_t normOff =

      appendBytes(normData.data(), normData.size() * sizeof(float));

  size_t colOff = appendBytes(colData.data(), colData.size() * sizeof(float));

  size_t idxOff =

      appendBytes(indices.data(), indices.size() * sizeof(uint32_t));

  while ((bin.size() % 4u) != 0u)

    bin.push_back(0);



  tg3_buffer buf{};

  buf.byte_length = bin.size();

  buf.data.data = bin.data();

  buf.data.count = bin.size();



  tg3_buffer_view bvs[4]{};

  bvs[0].buffer = 0;

  bvs[0].byte_offset = posOff;

  bvs[0].byte_length = posData.size() * sizeof(float);

  bvs[0].target = TG3_TARGET_ARRAY_BUFFER;



  bvs[1].buffer = 0;

  bvs[1].byte_offset = normOff;

  bvs[1].byte_length = normData.size() * sizeof(float);

  bvs[1].target = TG3_TARGET_ARRAY_BUFFER;



  bvs[2].buffer = 0;

  bvs[2].byte_offset = colOff;

  bvs[2].byte_length = colData.size() * sizeof(float);

  bvs[2].target = TG3_TARGET_ARRAY_BUFFER;



  bvs[3].buffer = 0;

  bvs[3].byte_offset = idxOff;

  bvs[3].byte_length = indices.size() * sizeof(uint32_t);

  bvs[3].target = TG3_TARGET_ELEMENT_ARRAY_BUFFER;



  double minVals[3] = {minX, minY, minZ};

  double maxVals[3] = {maxX, maxY, maxZ};



  tg3_accessor accs[4]{};

  accs[0].buffer_view = 0;

  accs[0].component_type = TG3_COMPONENT_TYPE_FLOAT;

  accs[0].count = verts.size();

  accs[0].type = TG3_TYPE_VEC3;

  accs[0].min_values = minVals;

  accs[0].min_values_count = 3;

  accs[0].max_values = maxVals;

  accs[0].max_values_count = 3;



  accs[1].buffer_view = 1;

  accs[1].component_type = TG3_COMPONENT_TYPE_FLOAT;

  accs[1].count = verts.size();

  accs[1].type = TG3_TYPE_VEC3;



  accs[2].buffer_view = 2;

  accs[2].component_type = TG3_COMPONENT_TYPE_FLOAT;

  accs[2].count = verts.size();

  accs[2].type = TG3_TYPE_VEC4;



  accs[3].buffer_view = 3;

  accs[3].component_type = TG3_COMPONENT_TYPE_UNSIGNED_INT;

  accs[3].count = indices.size();

  accs[3].type = TG3_TYPE_SCALAR;



  tg3_material mat{};

  mat.name.data = "TwodiVertexColorMat";

  mat.name.len = 19;

  mat.pbr_metallic_roughness.base_color_factor[0] = 1.0;

  mat.pbr_metallic_roughness.base_color_factor[1] = 1.0;

  mat.pbr_metallic_roughness.base_color_factor[2] = 1.0;

  mat.pbr_metallic_roughness.base_color_factor[3] = 1.0;

  mat.pbr_metallic_roughness.metallic_factor = 0.0;

  mat.pbr_metallic_roughness.roughness_factor = 0.85;

  mat.pbr_metallic_roughness.base_color_texture.index = -1;

  mat.pbr_metallic_roughness.metallic_roughness_texture.index = -1;

  mat.normal_texture.index = -1;

  mat.occlusion_texture.index = -1;

  mat.emissive_texture.index = -1;



  tg3_str_int_pair attrs[3]{};

  attrs[0].key.data = "POSITION";

  attrs[0].key.len = 8;

  attrs[0].value = 0;



  attrs[1].key.data = "NORMAL";

  attrs[1].key.len = 6;

  attrs[1].value = 1;



  attrs[2].key.data = "COLOR_0";

  attrs[2].key.len = 7;

  attrs[2].value = 2;



  tg3_primitive prim{};

  prim.attributes = attrs;

  prim.attributes_count = 3;

  prim.material = 0;

  prim.indices = 3;

  prim.mode = TG3_MODE_TRIANGLES;



  tg3_mesh mesh{};

  mesh.name.data = "TwodiMesh";

  mesh.name.len = 9;

  mesh.primitives = &prim;

  mesh.primitives_count = 1;



  tg3_node node{};

  node.name.data = "TwodiMesh";

  node.name.len = 9;

  node.camera = -1;

  node.skin = -1;

  node.mesh = 0;

  node.light = -1;

  node.emitter = -1;

  node.rotation[3] = 1.0;

  node.scale[0] = 1.0;

  node.scale[1] = 1.0;

  node.scale[2] = 1.0;



  int32_t rootNodes[1] = {0};

  tg3_scene scene{};

  scene.nodes = rootNodes;

  scene.nodes_count = 1;



  tg3_model model{};

  model.default_scene = 0;

  model.asset.version.data = "2.0";

  model.asset.version.len = 3;

  model.asset.generator.data = "twodi (tiny_gltf_v3)";

  model.asset.generator.len = 20;



  model.buffers = &buf;

  model.buffers_count = 1;

  model.buffer_views = bvs;

  model.buffer_views_count = 4;

  model.accessors = accs;

  model.accessors_count = 4;

  model.materials = &mat;

  model.materials_count = 1;

  model.meshes = &mesh;

  model.meshes_count = 1;

  model.nodes = &node;

  model.nodes_count = 1;

  model.scenes = &scene;

  model.scenes_count = 1;



  tg3_write_options opts{};

  tg3_write_options_init(&opts);

  opts.write_binary = isBinary ? 1 : 0;



  tg3_error_stack errs{};

  tg3_error_stack_init(&errs);



  tg3_error_code rc =

      tg3_write_to_file(&model, &errs, filePath.c_str(),

                        static_cast<uint32_t>(filePath.size()), &opts);



  tg3_error_stack_free(&errs);

  tg3_model_free(&model);



  if (rc != TG3_OK) {

    return false;

  }



  if (outTriangleCount) {

    *outTriangleCount = static_cast<int>(indices.size() / 3u);

  }

  return true;

}



inline bool exportGlb(const std::string &glbPath, const ShapeProject &proj,

                      float depthScale = 1.0f,

                      float exportScale = 1.0f / VOXEL_SIZE,

                      int *outTriangleCount = nullptr) {

  return writeModelFile(glbPath, proj, depthScale, exportScale, true,

                        outTriangleCount);

}



inline bool exportGltf(const std::string &gltfPath, const ShapeProject &proj,

                       float depthScale = 1.0f,

                       float exportScale = 1.0f / VOXEL_SIZE,

                       int *outTriangleCount = nullptr) {

  return writeModelFile(gltfPath, proj, depthScale, exportScale, false,

                        outTriangleCount);

}



} // namespace exporter_gltf
