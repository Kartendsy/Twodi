// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#pragma once



#ifdef __EMSCRIPTEN__

const char *vs = R"(#version 300 es

precision mediump float;

in vec3 vertexPosition;

in vec2 vertexTexCoord;

in vec3 vertexNormal;

in vec4 vertexColor;

uniform mat4 mvp;

uniform mat4 matModel;

out vec3 fragNormal;

out vec4 fragColor;

void main() {

    fragNormal = normalize(mat3(matModel) * vertexNormal);

    fragColor = vertexColor;

    gl_Position = mvp * vec4(vertexPosition, 1.0);

})";



const char *fs = R"(#version 300 es

precision mediump float;

in vec3 fragNormal;

in vec4 fragColor;

uniform vec3 lightDir;

out vec4 finalColor;

void main() {

    vec3 n = normalize(fragNormal);

    vec3 l = normalize(lightDir);

    float ndotl = max(dot(n, l), 0.0);

    float light = 0.45 + 0.55 * ndotl;

    finalColor = vec4(fragColor.rgb * light, fragColor.a);

})";

#else

// shader #version 330 desktop yang sudah ada

#endif



#include "../app/app_state.hpp"

#include "raylib.h"

#include "raymath.h"

#include "rlgl.h"



#include "../../libs/imgui/imgui.h"

#include <algorithm>

#include <cmath>



namespace viewport_3d {



inline Shader loadDirectionalShader() {

  const char *vs = R"(

#version 330

in vec3 vertexPosition;

in vec2 vertexTexCoord;

in vec3 vertexNormal;

in vec4 vertexColor;



uniform mat4 mvp;

uniform mat4 matModel;



out vec3 fragNormal;

out vec4 fragColor;



void main() {

    fragNormal = normalize(mat3(matModel) * vertexNormal);

    fragColor = vertexColor;

    gl_Position = mvp * vec4(vertexPosition, 1.0);

}

)";



  const char *fs = R"(

#version 330

in vec3 fragNormal;

in vec4 fragColor;



uniform vec3 lightDir;



out vec4 finalColor;



void main() {

    vec3 n = normalize(fragNormal);

    vec3 l = normalize(lightDir);

    float ndotl = max(dot(n, l), 0.0);

    float light = 0.45 + 0.55 * ndotl;

    finalColor = vec4(fragColor.rgb * light, fragColor.a);

}

)";



  Shader shader = LoadShaderFromMemory(vs, fs);

  int lightLoc = GetShaderLocation(shader, "lightDir");

  float dir[3] = {0.45f, 0.78f, 0.62f};

  SetShaderValue(shader, lightLoc, dir, SHADER_UNIFORM_VEC3);

  return shader;

}



inline void ensureRenderTextureSize(RenderTexture2D &rt, int width,

                                    int height) {

  int w = std::max(1, width);

  int h = std::max(1, height);

  if (rt.texture.width != w || rt.texture.height != h) {

    UnloadRenderTexture(rt);

    rt = LoadRenderTexture(w, h);

  }

}



inline void renderOffscreen(AppState &st) {

  if (!st.show3dViewport)

    return;



  BeginTextureMode(st.previewRT);

  ClearBackground(Color{27, 26, 36, 255});



  Camera3D cam{};

  cam.target = Vector3{0.0f, 0.0f, 0.0f};

  cam.up = Vector3{0.0f, 1.0f, 0.0f};

  cam.fovy = 45.0f;

  cam.projection = CAMERA_PERSPECTIVE;

  cam.position = Vector3{st.dist * std::cos(st.pitch) * std::sin(st.yaw),

                         st.dist * std::sin(st.pitch),

                         st.dist * std::cos(st.pitch) * std::cos(st.yaw)};



  BeginMode3D(cam);

  if (st.builtMesh.uploaded) {

    if (st.wireframe) {

      rlEnableWireMode();

      DrawMesh(st.builtMesh.mesh, st.meshMat, MatrixIdentity());

      rlDisableWireMode();

    } else {

      DrawMesh(st.builtMesh.mesh, st.meshMat, MatrixIdentity());

    }

  }

  DrawGrid(24, VOXEL_SIZE);

  EndMode3D();

  EndTextureMode();

}



inline void drawWindow(AppState &st) {

  if (!st.show3dViewport)

    return;



  if (st.focus3dTab) {

    ImGui::SetNextWindowFocus();

    st.focus3dTab = false;

  }



  if (ImGui::Begin("3D Viewport", &st.show3dViewport)) {

    ImGui::Checkbox("Wireframe", &st.wireframe);

    ImGui::SameLine();

    if (ImGui::Button("Reset Kamera")) {

      st.reset3dCamera();

    }

    ImGui::SameLine();

    ImGui::Text("Tris: %d", st.builtMesh.triangleCount);



    ImVec2 vpAvail = ImGui::GetContentRegionAvail();

    int vpW = std::max(64, static_cast<int>(vpAvail.x));

    int vpH = std::max(64, static_cast<int>(vpAvail.y));

    ensureRenderTextureSize(st.previewRT, vpW, vpH);



    ImVec2 vpMin = ImGui::GetCursorScreenPos();

    ImGui::InvisibleButton(

        "##vp3d", ImVec2(static_cast<float>(vpW), static_cast<float>(vpH)));



    if (ImGui::IsItemActive() &&

        ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {

      ImVec2 delta = ImGui::GetMouseDragDelta(ImGuiMouseButton_Left);

      st.yaw -= delta.x * 0.004f;

      st.pitch = std::clamp(st.pitch + delta.y * 0.004f, -1.4f, 1.4f);

      ImGui::ResetMouseDragDelta(ImGuiMouseButton_Left);

    }

    if (ImGui::IsItemHovered()) {

      float wheel = ImGui::GetIO().MouseWheel;

      if (wheel != 0.0f)

        st.dist = std::clamp(st.dist - wheel * 12.0f, 32.0f, 900.0f);

    }



    ImDrawList *dl = ImGui::GetWindowDrawList();

    dl->AddImage(static_cast<ImTextureID>(st.previewRT.texture.id), vpMin,

                 ImVec2(vpMin.x + vpW, vpMin.y + vpH), ImVec2(0.0f, 1.0f),

                 ImVec2(1.0f, 0.0f));

  }

  ImGui::End();

}



} // namespace viewport_3d
