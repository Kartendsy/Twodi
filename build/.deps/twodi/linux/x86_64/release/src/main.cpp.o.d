{
    depfiles = "main.o: src/main.cpp src/app/app_state.hpp  src/app/../core/mesh_builder.hpp src/app/../core/project.hpp  src/app/../../libs/imgui/imgui.h src/app/../../libs/imgui/imconfig.h  src/ui/editor_2d.hpp src/ui/main_menu.hpp src/ui/../io/exporter_gltf.hpp  src/ui/../io/../../libs/tinygltf/tiny_gltf_v3.h  src/ui/../io/exporter_obj.hpp src/ui/../io/image_importer.hpp  src/ui/../io/palette_gpl.hpp src/ui/../../libs/portable-file-dialogs.h  src/ui/ui_theme.hpp src/ui/../../libs/imgui/imgui_internal.h  src/ui/viewport_3d.hpp src/../libs/rlimgui/rlImGui.h  src/../libs/rlimgui/extras/IconsFontAwesome6.h\
",
    depfiles_format = "gcc",
    values = {
        "/usr/bin/g++",
        {
            "-m64",
            "-fvisibility=hidden",
            "-fvisibility-inlines-hidden",
            "-O3",
            "-std=c++17",
            "-Isrc",
            "-Isrc/app",
            "-Isrc/ui",
            "-Isrc/core",
            "-Isrc/io",
            "-Ilibs",
            "-Ilibs/imgui",
            "-Ilibs/rlimgui",
            "-Ilibs/tinygltf",
            "-DNDEBUG"
        }
    },
    files = {
        "src/main.cpp"
    }
}