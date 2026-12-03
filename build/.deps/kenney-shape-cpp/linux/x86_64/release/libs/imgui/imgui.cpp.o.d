{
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
    depfiles_format = "gcc",
    depfiles = "imgui.o: libs/imgui/imgui.cpp libs/imgui/imgui.h libs/imgui/imconfig.h  libs/imgui/imgui_internal.h\
",
    files = {
        "libs/imgui/imgui.cpp"
    }
}