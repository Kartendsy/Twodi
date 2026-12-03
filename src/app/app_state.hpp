// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../core/mesh_builder.hpp"

#include "../core/project.hpp"

#include "raylib.h"



#include "../../libs/imgui/imgui.h"

#include <cctype>

#include <string>



enum class ExportFormat { Obj, Glb, Gltf };



struct AppState {

  ShapeProject project{32, 32};

  PaintMode mode = PaintMode::Color;

  ToolType tool = ToolType::Brush;

  ExportFormat exportFmt = ExportFormat::Glb;



  int activeColor = 1;

  int activeDepth = 4;

  int innerDepth = 1;

  int newGridSizeInput = 32;

  float depthScale = 1.0f;

  float exportScale = 1.0f / VOXEL_SIZE;



  // State 2D Editor

  float zoom2d = 1.0f;

  ImVec2 pan2d{0.0f, 0.0f};

  bool showCheckerBg = true;

  bool showGridLines = true;

  bool showDepthNumbers = false;

  bool mirrorX = false;

  bool mirrorY = false;



  // Tekstur referensi untuk panduan saat mode Depth

  Texture2D refTex{};

  bool hasRefTex = false;

  bool showRefInDepth = true;

  float refOpacity = 0.50f;



  // Path & I/O

  std::string lastImagePath = "sprite.png";

  std::string lastGplPath = "palette.gpl";

  std::string lastExportPath = "twodi_export";



  bool autoResizeOnImported = true;

  bool edgeOnlyDepth = false;



  // State 3D Viewport & Layout

  bool wireframe = false;

  bool show3dViewport = true;

  bool focus3dTab = false;

  bool openNewGridModal = false;

  bool firstLayoutInit = true;

  bool meshDirty = true;



  float yaw = 0.65f;

  float pitch = 0.35f;

  float dist = 240.0f;



  RenderTexture2D previewRT{};

  BuiltRaylibMesh builtMesh{};

  Material meshMat{};



  std::string statusMsg = "twodi siap · Scroll zoom · Middle-drag pan · Klik "

                          "left image · Right-click remove";



  void reset2dView() {

    zoom2d = 1.0f;

    pan2d = ImVec2(0.0f, 0.0f);

  }



  void reset3dCamera() {

    yaw = 0.65f;

    pitch = 0.35f;

    dist = 240.0f;

  }



  void replaceRefTexture(const std::string &path) {

    if (hasRefTex) {

      UnloadTexture(refTex);

      refTex = Texture2D{};

      hasRefTex = false;

    }

    Image img = LoadImage(path.c_str());

    if (img.data != nullptr) {

      refTex = LoadTextureFromImage(img);

      SetTextureFilter(refTex, TEXTURE_FILTER_POINT);

      hasRefTex = (refTex.id != 0);

      UnloadImage(img);

    }

  }

};



inline ExportFormat detectFormatFromPath(const std::string &path,

                                         ExportFormat fallback) {

  size_t slash = path.find_last_of("/\\");

  size_t dot = path.find_last_of('.');

  if (dot == std::string::npos || (slash != std::string::npos && dot < slash)) {

    return fallback;

  }

  std::string ext = path.substr(dot);

  for (char &ch : ext) {

    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));

  }

  if (ext == ".obj")

    return ExportFormat::Obj;

  if (ext == ".glb")

    return ExportFormat::Glb;

  if (ext == ".gltf")

    return ExportFormat::Gltf;

  return fallback;

}



inline std::string ensureExtension(const std::string &path, ExportFormat fmt) {

  const char *ext = (fmt == ExportFormat::Obj)   ? ".obj"

                    : (fmt == ExportFormat::Glb) ? ".glb"

                                                 : ".gltf";

  size_t slash = path.find_last_of("/\\");

  size_t dot = path.find_last_of('.');

  if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) {

    return path.substr(0, dot) + ext;

  }

  return path + ext;

}



inline std::string ensureGplExtension(const std::string &path) {

  size_t slash = path.find_last_of("/\\");

  size_t dot = path.find_last_of('.');

  if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) {

    return path.substr(0, dot) + ".gpl";

  }

  return path + ".gpl";

}
