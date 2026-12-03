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
            "-Ilibs/tinygltf",
            "-Ilibs/imgui",
            "-Ilibs/rlimgui",
            "-DTINYGLTF3_ENABLE_FS",
            "-pthread",
            "-DNDEBUG"
        }
    },
    depfiles_format = "gcc",
    depfiles = "tinygltf_impl.o: src/tinygltf_impl.cpp  src/../libs/tinygltf/tiny_gltf_v3.h\
",
    files = {
        "src/tinygltf_impl.cpp"
    }
}