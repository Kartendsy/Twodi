{
    depfiles_format = "gcc",
    files = {
        "libs/rlimgui/rlImGui.cpp"
    },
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
            "-Ilibs/imgui",
            "-Ilibs/rlimgui",
            "-DNDEBUG"
        }
    }
}