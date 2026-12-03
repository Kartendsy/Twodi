{
    depfiles_format = "gcc",
    depfiles = "tiny_gltf_v3.o: libs/tinygltf/tiny_gltf_v3.c libs/tinygltf/tiny_gltf_v3.h  libs/tinygltf/tinygltf_json_c.h\
",
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-fvisibility=hidden",
            "-O3",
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
        "libs/tinygltf/tiny_gltf_v3.c"
    }
}