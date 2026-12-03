{
    depfiles_format = "gcc",
    depfiles = "imgui_demo.o: libs/imgui/imgui_demo.cpp libs/imgui/imgui.h  libs/imgui/imconfig.h\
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
        "libs/imgui/imgui_demo.cpp"
    }
}