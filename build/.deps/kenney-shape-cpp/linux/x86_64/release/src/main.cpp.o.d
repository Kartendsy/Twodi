{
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
            "-Ilibs/imgui",
            "-Ilibs/rlimgui",
            "-DNDEBUG"
        }
    },
    depfiles = "main.o: src/main.cpp src/mesh_builder.hpp src/project.hpp  src/../libs/imgui/imgui.h src/../libs/imgui/imconfig.h  src/../libs/imgui/imgui_internal.h src/../libs/portable-file-dialogs.h  src/../libs/rlimgui/rlImGui.h  src/../libs/rlimgui/extras/IconsFontAwesome6.h src/exporter_gltf.hpp  src/exporter_obj.hpp src/image_importer.hpp src/palette_gpl.hpp\
",
    files = {
        "src/main.cpp"
    }
}