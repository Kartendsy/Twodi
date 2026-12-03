{
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-fvisibility=hidden",
            "-O3",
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
    depfiles = "tiny_gltf_v3.o: libs/tinygltf/tiny_gltf_v3.c libs/tinygltf/tiny_gltf_v3.h  libs/tinygltf/tinygltf_json_c.h\
",
    files = {
        "libs/tinygltf/tiny_gltf_v3.c"
    }
}