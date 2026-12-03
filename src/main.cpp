// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Kartendsy



#include "app/app_state.hpp"

#include "core/mesh_builder.hpp"

#include "ui/editor_2d.hpp"

#include "ui/main_menu.hpp"

#include "ui/ui_theme.hpp"

#include "ui/viewport_3d.hpp"



#include "../libs/imgui/imgui.h"

#include "../libs/rlimgui/rlImGui.h"

#include "raylib.h"



#ifndef __EMSCRIPTEN__

#include "../libs/portable-file-dialogs.h"

#else

#include <emscripten/emscripten.h>

#endif



static void updateFrame(void *arg) {

  AppState *state = static_cast<AppState *>(arg);

  ImGuiIO &io = ImGui::GetIO();



  if (!io.WantTextInput && io.KeyCtrl) {

    if (ImGui::IsKeyPressed(ImGuiKey_Z, false)) {

      if (io.KeyShift)

        main_menu::triggerRedo(*state);

      else

        main_menu::triggerUndo(*state);

    } else if (ImGui::IsKeyPressed(ImGuiKey_Y, false)) {

      main_menu::triggerRedo(*state);

    }

  }



  if (state->meshDirty) {

    state->builtMesh.destroy();

    state->builtMesh =

        mesh_builder::buildMesh(state->project, state->depthScale);

    state->meshDirty = false;

  }



  viewport_3d::renderOffscreen(*state);



  BeginDrawing();

  ClearBackground(Color{20, 19, 27, 255});

  rlImGuiBegin();



  ImGuiViewport *mainVp = ImGui::GetMainViewport();

  ImGui::SetNextWindowPos(mainVp->WorkPos);

  ImGui::SetNextWindowSize(mainVp->WorkSize);

  ImGui::SetNextWindowViewport(mainVp->ID);



  ImGuiWindowFlags hostFlags =

      ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking |

      ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |

      ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |

      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;



  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

  ImGui::Begin("##MainDockHost", nullptr, hostFlags);

  ImGui::PopStyleVar(2);



  main_menu::drawMenuBarAndPopups(*state);



  ImGuiID dockspaceId = ImGui::GetID("TwodiDockSpace");

  ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f),

                   ImGuiDockNodeFlags_PassthruCentralNode);



  if (state->firstLayoutInit) {

    state->firstLayoutInit = false;

    buildInitialDockLayout(dockspaceId, mainVp->WorkSize);

  }

  ImGui::End();



  editor_2d::drawWindow(*state);

  viewport_3d::drawWindow(*state);



  rlImGuiEnd();

  EndDrawing();

}



int main() {

#ifndef __EMSCRIPTEN__

  pfd::settings::rescan();

#endif

  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

  InitWindow(1280, 760, "Twodi");

  SetTargetFPS(60);

  rlImGuiSetup(true);

  SetupImGuiStyle();



  ImGuiIO &io = ImGui::GetIO();

  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;



  AppState state{};

  state.previewRT = LoadRenderTexture(800, 600);

  state.meshMat = LoadMaterialDefault();

  state.meshMat.shader = viewport_3d::loadDirectionalShader();



#ifdef __EMSCRIPTEN__

  emscripten_set_main_loop_arg(updateFrame, &state, 0, 1);

#else

  while (!WindowShouldClose()) {

    updateFrame(&state);

  }

#endif



  if (state.hasRefTex) {

    UnloadTexture(state.refTex);

  }

  state.builtMesh.destroy();

  UnloadShader(state.meshMat.shader);

  state.meshMat.shader = Shader{};

  UnloadMaterial(state.meshMat);

  UnloadRenderTexture(state.previewRT);

  rlImGuiShutdown();

  CloseWindow();

  return 0;

}
