{
    depfiles_format = "gcc",
    depfiles = "imgui_draw.o: libs/imgui/imgui_draw.cpp libs/imgui/imgui.h  libs/imgui/imconfig.h libs/imgui/imgui_internal.h  libs/imgui/imstb_rectpack.h libs/imgui/imstb_truetype.h\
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
        "libs/imgui/imgui_draw.cpp"
    }
}