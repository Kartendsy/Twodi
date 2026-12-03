// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#include "../app/app_state.hpp"

#include "main_menu.hpp"

#include "ui_theme.hpp"



#include "../../libs/imgui/imgui.h"

#include <algorithm>

#include <cmath>

#include <cstdio>



namespace editor_2d {



inline void applyMirrored(AppState &st, int gx, int gy,

                          ToolType effectiveTool) {

  int coords[4][2] = {

      {gx, gy},

      {st.mirrorX ? (st.project.width - 1 - gx) : gx, gy},

      {gx, st.mirrorY ? (st.project.height - 1 - gy) : gy},

      {st.mirrorX ? (st.project.width - 1 - gx) : gx,

       st.mirrorY ? (st.project.height - 1 - gy) : gy},

  };



  for (int i = 0; i < 4; ++i) {

    int tx = coords[i][0];

    int ty = coords[i][1];

    if (!st.project.isInside(tx, ty))

      continue;



    bool duplicate = false;

    for (int j = 0; j < i; ++j) {

      if (coords[j][0] == tx && coords[j][1] == ty) {

        duplicate = true;

        break;

      }

    }

    if (duplicate)

      continue;



    st.project.applyTool(tx, ty, effectiveTool, st.mode,

                         static_cast<uint8_t>(st.activeColor),

                         static_cast<uint8_t>(st.activeDepth), st.edgeOnlyDepth,

                         static_cast<uint8_t>(st.innerDepth));

  }

}



inline void drawWindow(AppState &st) {

  ImGuiIO &io = ImGui::GetIO();

  ImGui::Begin("2D Editor");



  ImGui::BeginDisabled(!st.project.canUndo());

  if (ImGui::Button("Undo"))

    main_menu::triggerUndo(st);

  ImGui::EndDisabled();

  ImGui::SameLine();

  ImGui::BeginDisabled(!st.project.canRedo());

  if (ImGui::Button("Redo"))

    main_menu::triggerRedo(st);

  ImGui::EndDisabled();

  ImGui::SameLine();



  if (ImGui::RadioButton("Warna", st.mode == PaintMode::Color))

    st.mode = PaintMode::Color;

  ImGui::SameLine();

  if (ImGui::RadioButton("Depth", st.mode == PaintMode::Depth))

    st.mode = PaintMode::Depth;

  ImGui::SameLine();

  bool displayNumbers = st.showDepthNumbers || (st.mode == PaintMode::Depth);

  if (ImGui::Checkbox("Angka Depth", &displayNumbers)) {

    st.showDepthNumbers = displayNumbers;

  }

  ImGui::SameLine();

  ImGui::Checkbox("Ref Texture", &st.showRefInDepth);



  if (ImGui::RadioButton("Brush", st.tool == ToolType::Brush))

    st.tool = ToolType::Brush;

  ImGui::SameLine();

  if (ImGui::RadioButton("Eraser", st.tool == ToolType::Eraser))

    st.tool = ToolType::Eraser;

  ImGui::SameLine();

  if (ImGui::RadioButton("Fill", st.tool == ToolType::Fill))

    st.tool = ToolType::Fill;

  ImGui::SameLine();

  ImGui::Checkbox("Mirror X", &st.mirrorX);

  ImGui::SameLine();

  ImGui::Checkbox("Mirror Y", &st.mirrorY);



  if (ImGui::Button("-")) {

    st.zoom2d = std::clamp(st.zoom2d * 0.8f, 0.25f, 16.0f);

  }

  ImGui::SameLine();

  ImGui::Text("%.0f%%", st.zoom2d * 100.0f);

  ImGui::SameLine();

  if (ImGui::Button("+")) {

    st.zoom2d = std::clamp(st.zoom2d * 1.25f, 0.25f, 16.0f);

  }

  ImGui::SameLine();

  if (ImGui::Button("Reset View")) {

    st.reset2dView();

  }

  ImGui::SameLine();

  ImGui::Checkbox("Checker BG", &st.showCheckerBg);

  ImGui::SameLine();

  ImGui::Checkbox("Grid", &st.showGridLines);



  if (st.mode == PaintMode::Depth) {

    if (st.hasRefTex && st.showRefInDepth) {

      ImGui::SetNextItemWidth(160.0f);

      ImGui::SliderFloat("Ref Opacity", &st.refOpacity, 0.10f, 1.0f, "%.2f");

    }

    for (int d = 1; d <= 16; ++d) {

      ImGui::PushID(200 + d);

      bool sel = (st.activeDepth == d);

      if (sel)

        ImGui::PushStyleColor(ImGuiCol_Button,

                              ImVec4(0.88f, 0.63f, 0.52f, 0.95f));

      char buf[8];

      std::snprintf(buf, sizeof(buf), "%d", d);

      if (ImGui::Button(buf, ImVec2(26, 24))) {

        st.activeDepth = d;

        if (st.edgeOnlyDepth) {

          st.project.applyEdgeOnlyDepth(static_cast<uint8_t>(st.activeDepth),

                                        static_cast<uint8_t>(st.innerDepth),

                                        true);

          st.meshDirty = true;

        }

      }

      if (sel)

        ImGui::PopStyleColor();

      ImGui::PopID();

      if (d % 8 != 0)

        ImGui::SameLine();

    }

  } else {

    for (int i = 0; i < PALETTE_COUNT; ++i) {

      Color pc = st.project.palette[static_cast<size_t>(i)];

      ImVec4 colVec{pc.r / 255.0f, pc.g / 255.0f, pc.b / 255.0f, 1.0f};

      ImGui::PushID(i);

      if (ImGui::ColorButton("##pal", colVec, 0, ImVec2(24, 24))) {

        st.activeColor = i + 1;

      }

      ImGui::PopID();

      if ((i + 1) % 8 != 0)

        ImGui::SameLine();

    }

  }



  ImGui::Separator();

  ImVec2 avail2d = ImGui::GetContentRegionAvail();

  float vpW2d = std::max(64.0f, avail2d.x);

  float vpH2d = std::max(64.0f, avail2d.y);



  float aspect = static_cast<float>(st.project.width) /

                 std::max(1.0f, static_cast<float>(st.project.height));

  float baseW = vpW2d * 0.88f;

  float baseH = baseW / aspect;

  if (baseH > vpH2d * 0.88f) {

    baseH = vpH2d * 0.88f;

    baseW = baseH * aspect;

  }



  float canvasW = std::max(16.0f, baseW * st.zoom2d);

  float canvasH = std::max(16.0f, baseH * st.zoom2d);



  ImVec2 vpMin2d = ImGui::GetCursorScreenPos();

  ImVec2 vpMax2d(vpMin2d.x + vpW2d, vpMin2d.y + vpH2d);

  ImGui::InvisibleButton("##canvas_area_2d", ImVec2(vpW2d, vpH2d));



  bool areaHovered = ImGui::IsItemHovered();

  bool areaActive = ImGui::IsItemActive();

  ImVec2 mp = ImGui::GetMousePos();



  if (areaHovered && io.MouseWheel != 0.0f) {

    float oldZoom = st.zoom2d;

    float factor = (io.MouseWheel > 0.0f) ? 1.15f : (1.0f / 1.15f);

    st.zoom2d = std::clamp(st.zoom2d * factor, 0.25f, 16.0f);

    float ratio = st.zoom2d / oldZoom;



    ImVec2 centerBefore(vpMin2d.x + vpW2d * 0.5f + st.pan2d.x,

                        vpMin2d.y + vpH2d * 0.5f + st.pan2d.y);

    ImVec2 offsetFromCenter(mp.x - centerBefore.x, mp.y - centerBefore.y);

    st.pan2d.x -= offsetFromCenter.x * (ratio - 1.0f);

    st.pan2d.y -= offsetFromCenter.y * (ratio - 1.0f);

  }



  bool panInputDown = ImGui::IsMouseDown(ImGuiMouseButton_Middle) ||

                      (ImGui::IsKeyDown(ImGuiKey_Space) &&

                       ImGui::IsMouseDown(ImGuiMouseButton_Left));

  if ((areaHovered || areaActive) && panInputDown) {

    st.pan2d.x += io.MouseDelta.x;

    st.pan2d.y += io.MouseDelta.y;

  }



  ImVec2 cMin(vpMin2d.x + (vpW2d - canvasW) * 0.5f + st.pan2d.x,

              vpMin2d.y + (vpH2d - canvasH) * 0.5f + st.pan2d.y);

  ImVec2 cMax(cMin.x + canvasW, cMin.y + canvasH);



  float cw = canvasW / st.project.width;

  float ch = canvasH / st.project.height;



  int hoverGx = static_cast<int>(std::floor((mp.x - cMin.x) / cw));

  int hoverGy = static_cast<int>(std::floor((mp.y - cMin.y) / ch));

  bool hasHoverCell = areaHovered && st.project.isInside(hoverGx, hoverGy);



  bool drawLeft = ImGui::IsMouseDown(ImGuiMouseButton_Left) &&

                  !ImGui::IsKeyDown(ImGuiKey_Space);

  bool drawRight = ImGui::IsMouseDown(ImGuiMouseButton_Right);



  if ((areaHovered || areaActive) && (drawLeft || drawRight)) {

    if (hasHoverCell) {

      st.project.beginStroke();

      ToolType effectiveTool = drawRight ? ToolType::Eraser : st.tool;

      applyMirrored(st, hoverGx, hoverGy, effectiveTool);

      st.meshDirty = true;

    }

  } else if (st.project.strokeActive && !drawLeft && !drawRight) {

    st.project.endStroke();

  }



  ImDrawList *dl = ImGui::GetWindowDrawList();

  dl->PushClipRect(vpMin2d, vpMax2d, true);

  dl->AddRectFilled(vpMin2d, vpMax2d, IM_COL32(22, 21, 30, 255));



  ImVec2 visMin(std::max(cMin.x, vpMin2d.x), std::max(cMin.y, vpMin2d.y));

  ImVec2 visMax(std::min(cMax.x, vpMax2d.x), std::min(cMax.y, vpMax2d.y));



  if (visMax.x > visMin.x && visMax.y > visMin.y) {

    if (st.showCheckerBg) {

      const float checkerPx = 16.0f;

      int colStart = std::max(

          0, static_cast<int>(std::floor((visMin.x - cMin.x) / checkerPx)));

      int colEnd = static_cast<int>(std::ceil((visMax.x - cMin.x) / checkerPx));

      int rowStart = std::max(

          0, static_cast<int>(std::floor((visMin.y - cMin.y) / checkerPx)));

      int rowEnd = static_cast<int>(std::ceil((visMax.y - cMin.y) / checkerPx));



      ImU32 darkTile = IM_COL32(34, 33, 45, 255);

      ImU32 lightTile = IM_COL32(48, 46, 62, 255);



      for (int r = rowStart; r < rowEnd; ++r) {

        float y0 = std::max(visMin.y, cMin.y + r * checkerPx);

        float y1 = std::min(visMax.y, cMin.y + (r + 1) * checkerPx);

        if (y1 <= y0)

          continue;

        for (int cIdx = colStart; cIdx < colEnd; ++cIdx) {

          float x0 = std::max(visMin.x, cMin.x + cIdx * checkerPx);

          float x1 = std::min(visMax.x, cMin.x + (cIdx + 1) * checkerPx);

          if (x1 <= x0)

            continue;

          ImU32 tc = ((r + cIdx) % 2 == 0) ? darkTile : lightTile;

          dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), tc);

        }

      }

    } else {

      dl->AddRectFilled(visMin, visMax, IM_COL32(32, 31, 42, 255));

    }



    bool overlayRef =

        st.hasRefTex && st.showRefInDepth && (st.mode == PaintMode::Depth);

    if (overlayRef) {

      float u0 = std::clamp((visMin.x - cMin.x) / canvasW, 0.0f, 1.0f);

      float v0 = std::clamp((visMin.y - cMin.y) / canvasH, 0.0f, 1.0f);

      float u1 = std::clamp((visMax.x - cMin.x) / canvasW, 0.0f, 1.0f);

      float v1 = std::clamp((visMax.y - cMin.y) / canvasH, 0.0f, 1.0f);

      uint8_t alpha =

          static_cast<uint8_t>(std::clamp(st.refOpacity, 0.0f, 1.0f) * 255.0f);

      dl->AddImage(static_cast<ImTextureID>(st.refTex.id), visMin, visMax,

                   ImVec2(u0, v0), ImVec2(u1, v1),

                   IM_COL32(255, 255, 255, alpha));

    }



    int startX =

        std::clamp(static_cast<int>(std::floor((visMin.x - cMin.x) / cw)), 0,

                   st.project.width);

    int endX = std::clamp(static_cast<int>(std::ceil((visMax.x - cMin.x) / cw)),

                          0, st.project.width);

    int startY =

        std::clamp(static_cast<int>(std::floor((visMin.y - cMin.y) / ch)), 0,

                   st.project.height);

    int endY = std::clamp(static_cast<int>(std::ceil((visMax.y - cMin.y) / ch)),

                          0, st.project.height);



    ImFont *font = ImGui::GetFont();

    float fontSize = std::clamp(std::min(cw, ch) * 0.55f, 9.0f, 18.0f);



    for (int y = startY; y < endY; ++y) {

      for (int x = startX; x < endX; ++x) {

        const Cell &c = st.project.cellAt(x, y);

        if (c.colorIdx == 0 || c.depth == 0)

          continue;



        ImVec2 p0(cMin.x + x * cw, cMin.y + y * ch);

        ImVec2 p1(cMin.x + (x + 1) * cw, cMin.y + (y + 1) * ch);



        uint8_t r = 0, g = 0, b = 0;

        uint8_t cellAlpha = 255;

        if (st.mode == PaintMode::Depth) {

          uint8_t v = static_cast<uint8_t>(50 + (c.depth * 190) / 16);

          r = g = b = v;

          if (overlayRef) {

            cellAlpha = 120;

          }

        } else {

          Color pc = st.project.palette[static_cast<size_t>(c.colorIdx - 1)];

          r = pc.r;

          g = pc.g;

          b = pc.b;

        }

        dl->AddRectFilled(p0, p1, IM_COL32(r, g, b, cellAlpha));



        if (displayNumbers && std::min(cw, ch) >= 11.0f) {

          char numBuf[8];

          std::snprintf(numBuf, sizeof(numBuf), "%d",

                        static_cast<int>(c.depth));

          ImVec2 ts = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, numBuf);

          ImVec2 tPos(p0.x + (cw - ts.x) * 0.5f, p0.y + (ch - ts.y) * 0.5f);

          dl->AddText(font, fontSize, tPos, contrastTextColor(r, g, b), numBuf);

        }

      }

    }



    if (st.showGridLines && std::min(cw, ch) >= 4.0f) {

      ImU32 gridCol = IM_COL32(255, 248, 240, 26);

      for (int x = startX; x <= endX; ++x) {

        float gx = cMin.x + x * cw;

        dl->AddLine(ImVec2(gx, visMin.y), ImVec2(gx, visMax.y), gridCol, 1.0f);

      }

      for (int y = startY; y <= endY; ++y) {

        float gy = cMin.y + y * ch;

        dl->AddLine(ImVec2(visMin.x, gy), ImVec2(visMax.x, gy), gridCol, 1.0f);

      }

    }

  }



  dl->AddRect(cMin, cMax, IM_COL32(235, 185, 155, 140), 0.0f, 0, 1.5f);



  if (hasHoverCell) {

    ImVec2 hp0(cMin.x + hoverGx * cw, cMin.y + hoverGy * ch);

    ImVec2 hp1(cMin.x + (hoverGx + 1) * cw, cMin.y + (hoverGy + 1) * ch);

    dl->AddRect(hp0, hp1, IM_COL32(245, 189, 154, 235), 0.0f, 0, 2.0f);

  }



  if (st.mirrorX) {

    float mx = cMin.x + canvasW * 0.5f;

    dl->AddLine(ImVec2(mx, cMin.y), ImVec2(mx, cMax.y),

                IM_COL32(148, 196, 255, 175), 1.5f);

  }

  if (st.mirrorY) {

    float my = cMin.y + canvasH * 0.5f;

    dl->AddLine(ImVec2(cMin.x, my), ImVec2(cMax.x, my),

                IM_COL32(245, 154, 178, 175), 1.5f);

  }



  dl->PopClipRect();

  ImGui::End();

}



} // namespace editor_2d
