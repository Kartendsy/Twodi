{
    depfiles_format = "gcc",
    files = {
        "libs/imgui/imgui_tables.cpp"
    },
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
    depfiles = "imgui_tables.o: libs/imgui/imgui_tables.cpp libs/imgui/imgui.h  libs/imgui/imconfig.h libs/imgui/imgui_internal.h\
"
}