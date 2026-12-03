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
            "-Ilibs",
            "-Ilibs/imgui",
            "-Ilibs/rlimgui",
            "-Ilibs/tinygltf",
            "-DNDEBUG"
        }
    },
    files = {
        "libs/imgui/imgui_widgets.cpp"
    },
    depfiles_format = "gcc",
    depfiles = "imgui_widgets.o: libs/imgui/imgui_widgets.cpp libs/imgui/imgui.h  libs/imgui/imconfig.h libs/imgui/imgui_internal.h  libs/imgui/imstb_textedit.h\
"
}