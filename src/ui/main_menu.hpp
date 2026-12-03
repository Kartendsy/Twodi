// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy

#pragma once

#include "../app/app_state.hpp"

#include "../io/exporter_gltf.hpp"

#include "../io/exporter_obj.hpp"

#include "../io/image_importer.hpp"

#include "../io/palette_gpl.hpp"

#include "../../libs/imgui/imgui.h"

#include "../../libs/portable-file-dialogs.h"

#include <algorithm>

#include <string>

#include <vector>

namespace main_menu {

inline void triggerUndo(AppState &st) {

  if (st.project.undo()) {

    st.newGridSizeInput = st.project.width;

    st.meshDirty = true;

    st.statusMsg = "Undo";
  }
}

inline void triggerRedo(AppState &st) {

  if (st.project.redo()) {

    st.newGridSizeInput = st.project.width;

    st.meshDirty = true;

    st.statusMsg = "Redo";
  }
}

inline void createNewGrid(AppState &st, int size) {

  int clampedSize = std::clamp(size, 4, MAX_GRID_SIZE);

  st.project.resize(clampedSize, clampedSize, true);

  st.newGridSizeInput = clampedSize;

  st.reset2dView();

  st.meshDirty = true;

  st.statusMsg = "Grid baru dibuat (" + std::to_string(clampedSize) + "x" +

                 std::to_string(clampedSize) + ")";
}

inline void importImageFromPath(AppState &st, const std::string &path) {

  int colCount = 0;

  int cellCount = 0;

  if (image_importer::importImageToProject(

          path, st.project, static_cast<uint8_t>(st.activeDepth),

          st.autoResizeOnImported, st.edgeOnlyDepth,

          static_cast<uint8_t>(st.innerDepth), colCount, cellCount)) {

    st.replaceRefTexture(path);

    st.lastImagePath = path;

    st.newGridSizeInput = st.project.width;

    st.reset2dView();

    st.meshDirty = true;

    st.statusMsg = "Imported " + path + " (" +
                   std::to_string(st.project.width) +

                   "x" + std::to_string(st.project.height) + ", " +

                   std::to_string(colCount) + " colors, " +

                   std::to_string(cellCount) + " sel)";

  } else {

    st.statusMsg = "Failed to import image: " + path;
  }
}

inline void exportModelToPath(AppState &st, const std::string &path,

                              ExportFormat fmt) {

  ExportFormat resolvedFmt = detectFormatFromPath(path, fmt);

  std::string targetPath = ensureExtension(path, resolvedFmt);

  int triCount = 0;

  bool ok = false;

  if (resolvedFmt == ExportFormat::Obj) {

    ok = exporter_obj::exportProject(targetPath, st.project, st.depthScale,

                                     st.exportScale, &triCount);

  } else if (resolvedFmt == ExportFormat::Glb) {

    ok = exporter_gltf::exportGlb(targetPath, st.project, st.depthScale,

                                  st.exportScale, &triCount);

  } else {

    ok = exporter_gltf::exportGltf(targetPath, st.project, st.depthScale,

                                   st.exportScale, &triCount);
  }

  if (ok) {

    st.lastExportPath = targetPath;

    st.exportFmt = resolvedFmt;

    st.statusMsg =

        "Export " + std::to_string(triCount) + " tris ke " + targetPath;

  } else {

    st.statusMsg = "Failed export ke " + targetPath;
  }
}

inline void triggerImportImageDialog(AppState &st) {

  auto selection =

      pfd::open_file(

          "Imported Image ke twodi", st.lastImagePath,

          {"Image Files", "*.png *.jpg *.jpeg *.bmp *.tga", "All Files", "*"},

          pfd::opt::none)

          .result();

  if (!selection.empty()) {

    importImageFromPath(st, selection[0]);
  }
}

inline void triggerImportGplDialog(AppState &st) {

  auto selection = pfd::open_file("Imported Palette (.gpl)", st.lastGplPath,

                                  {"GIMP Palette", "*.gpl", "All Files", "*"},

                                  pfd::opt::none)

                       .result();

  if (!selection.empty()) {

    int count = 0;

    if (palette_gpl::loadIntoProject(selection[0], st.project, count)) {

      st.lastGplPath = selection[0];

      st.meshDirty = true;

      st.statusMsg =

          "Imported " + std::to_string(count) + " colors from " + selection[0];

    } else {

      st.statusMsg = "Failed to import .gpl: " + selection[0];
    }
  }
}

inline void triggerExportGplDialog(AppState &st) {

  std::string picked =

      pfd::save_file(

          "Export Palette (.gpl)", ensureGplExtension(st.lastGplPath),

          {"GIMP Palette", "*.gpl", "All Files", "*"}, pfd::opt::none)

          .result();

  if (!picked.empty()) {

    std::string target = ensureGplExtension(picked);

    if (palette_gpl::saveFromProject(target, st.project)) {

      st.lastGplPath = target;

      st.statusMsg = "Palette saved to " + target;

    } else {

      st.statusMsg = "Failed export .gpl ke " + target;
    }
  }
}

inline void triggerExportModelDialog(AppState &st, ExportFormat fmt) {

  st.exportFmt = fmt;

  std::string defaultTarget = ensureExtension(st.lastExportPath, st.exportFmt);

  std::vector<std::string> filters =

      (st.exportFmt == ExportFormat::Obj)

          ? std::vector<std::string>{"Wavefront OBJ", "*.obj", "All Files", "*"}

          : (st.exportFmt == ExportFormat::Glb)

                ? std::vector<std::string>{"glTF Binary", "*.glb", "All Files",
                                           "*"}

                : std::vector<std::string>{"glTF JSON", "*.gltf", "All Files",
                                           "*"};

  std::string picked = pfd::save_file("Export Model 3D from twodi",

                                      defaultTarget, filters, pfd::opt::none)

                           .result();

  if (!picked.empty()) {

    exportModelToPath(st, picked, st.exportFmt);
  }
}

inline void drawMenuBarAndPopups(AppState &st) {

  if (ImGui::BeginMenuBar()) {

    if (ImGui::BeginMenu("File")) {

      if (ImGui::MenuItem("New Grid...")) {

        st.newGridSizeInput = st.project.width;

        st.openNewGridModal = true;
      }

      ImGui::Separator();

      ImGui::Checkbox("Adjust the Grid Size During Import",

                      &st.autoResizeOnImported);

      if (ImGui::MenuItem("Imported Image...")) {

        triggerImportImageDialog(st);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Imported Palette (.gpl)...")) {

        triggerImportGplDialog(st);
      }

      if (ImGui::MenuItem("Export Palette (.gpl)...")) {

        triggerExportGplDialog(st);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Export OBJ...")) {

        triggerExportModelDialog(st, ExportFormat::Obj);
      }

      if (ImGui::MenuItem("Export GLB...")) {

        triggerExportModelDialog(st, ExportFormat::Glb);
      }

      if (ImGui::MenuItem("Export GLTF...")) {

        triggerExportModelDialog(st, ExportFormat::Gltf);
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {

      if (ImGui::MenuItem("Undo", "Ctrl+Z", false, st.project.canUndo())) {

        triggerUndo(st);
      }

      if (ImGui::MenuItem("Redo", "Ctrl+Y", false, st.project.canRedo())) {

        triggerRedo(st);
      }

      ImGui::Separator();

      if (ImGui::MenuItem("Reset 2D Zoom & Pan")) {

        st.reset2dView();
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Depth")) {

      ImGui::Checkbox("Edge-Only Depth", &st.edgeOnlyDepth);

      ImGui::Separator();

      ImGui::SliderInt("Depth (Z)", &st.activeDepth, 1, 16);

      st.innerDepth = std::min(st.innerDepth, st.activeDepth);

      ImGui::SliderInt("Inner Depth", &st.innerDepth, 1,

                       std::max(1, st.activeDepth));

      if (ImGui::SliderFloat("Depth Scale", &st.depthScale, 0.25f, 4.0f,

                             "%.2f")) {

        st.meshDirty = true;
      }

      if (ImGui::Button("Apply Edge-Only")) {

        st.project.applyEdgeOnlyDepth(static_cast<uint8_t>(st.activeDepth),

                                      static_cast<uint8_t>(st.innerDepth),

                                      true);

        st.meshDirty = true;

        st.statusMsg = "Edge-only depth diterapkan";
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {

      ImGui::Checkbox("Show 3D Viewport Tab", &st.show3dViewport);

      if (ImGui::MenuItem("Focus 3D Viewport Tab")) {

        st.show3dViewport = true;

        st.focus3dTab = true;
      }

      ImGui::Checkbox("Checkerboard Background", &st.showCheckerBg);

      ImGui::Checkbox("Pixel Grid Lines", &st.showGridLines);

      ImGui::Separator();

      if (ImGui::MenuItem("Reset Dock Layout")) {

        st.firstLayoutInit = true;
      }

      if (ImGui::MenuItem("Reset 3D Camera")) {

        st.reset3dCamera();
      }

      ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Export")) {

      if (ImGui::RadioButton("GLB", st.exportFmt == ExportFormat::Glb))

        st.exportFmt = ExportFormat::Glb;

      if (ImGui::RadioButton("GLTF", st.exportFmt == ExportFormat::Gltf))

        st.exportFmt = ExportFormat::Gltf;

      if (ImGui::RadioButton("OBJ", st.exportFmt == ExportFormat::Obj))

        st.exportFmt = ExportFormat::Obj;

      ImGui::Separator();

      ImGui::SliderFloat("Export Scale", &st.exportScale, 0.01f, 2.0f, "%.3f");

      if (ImGui::MenuItem("Export via Dialog...")) {

        triggerExportModelDialog(st, st.exportFmt);
      }

      ImGui::EndMenu();
    }

    ImGui::EndMenuBar();
  }

  if (st.openNewGridModal) {

    ImGui::OpenPopup("New Grid Size");

    st.openNewGridModal = false;
  }

  if (ImGui::BeginPopupModal("New Grid Size", nullptr,

                             ImGuiWindowFlags_AlwaysAutoResize)) {

    ImGui::Text("Select a new grid size (square, max %d):", MAX_GRID_SIZE);

    ImGui::Spacing();

    if (ImGui::Button("16x16"))

      st.newGridSizeInput = 16;

    ImGui::SameLine();

    if (ImGui::Button("32x32"))

      st.newGridSizeInput = 32;

    ImGui::SameLine();

    if (ImGui::Button("64x64"))

      st.newGridSizeInput = 64;

    ImGui::SliderInt("Size", &st.newGridSizeInput, 4, MAX_GRID_SIZE);

    ImGui::Spacing();

    if (ImGui::Button("Create Grid", ImVec2(110, 0))) {

      createNewGrid(st, st.newGridSizeInput);

      ImGui::CloseCurrentPopup();
    }

    ImGui::SameLine();

    if (ImGui::Button("Cancel", ImVec2(110, 0))) {

      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }
}

} // namespace main_menu
