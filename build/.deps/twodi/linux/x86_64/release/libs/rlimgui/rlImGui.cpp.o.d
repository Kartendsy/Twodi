{
    depfiles_format = "gcc",
    depfiles = "rlImGui.o: libs/rlimgui/rlImGui.cpp libs/rlimgui/rlImGui.h  libs/rlimgui/extras/IconsFontAwesome6.h libs/rlimgui/imgui_impl_raylib.h  libs/imgui/imgui.h libs/imgui/imconfig.h  libs/rlimgui/extras/FA6FreeSolidFontData.h\
",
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
        "libs/rlimgui/rlImGui.cpp"
    }
}