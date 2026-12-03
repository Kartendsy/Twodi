add_rules("mode.debug", "mode.release")
set_languages("cxx17")

if is_plat("wasm") then
    add_requires("raylib", { configs = { platform = "Web" } })
else
    add_requires("raylib")
end

add_requires("raylib")

target("twodi")
    set_kind("binary")
    add_packages("raylib")
    add_files(
        "src/*.cpp",
        "src/**.cpp",
        "libs/imgui/*.cpp",
        "libs/rlimgui/*.cpp",
        "libs/tinygltf/tiny_gltf_v3.c"
    )
    add_includedirs(
        "src",
        "src/app",
        "src/ui",
        "src/core",
        "src/io",
        "libs",
        "libs/imgui",
        "libs/rlimgui",
        "libs/tinygltf"
    )
