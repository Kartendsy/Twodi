add_rules("mode.debug", "mode.release")
set_languages("cxx17")

if is_plat("wasm") then
    add_requires("raylib", { configs = { platform = "Web" } })
else
    add_requires("raylib")
end

target("twodi")
    set_kind("binary")
    add_files("src/*.cpp", "libs/imgui/*.cpp", "libs/rlimgui/*.cpp")
    add_includedirs("src", "libs", "libs/imgui", "libs/rlimgui", "libs/tinygltf")
    add_packages("raylib")

    if is_plat("wasm") then
        set_extension(".html")
        add_ldflags(
            "-sUSE_GLFW=3",
            "-sUSE_WEBGL2=1",
            "-sFULL_ES3=1",
            "-sALLOW_MEMORY_GROWTH=1",
            "-sEXPORTED_RUNTIME_METHODS=['ccall','cwrap']",
            { force = true }
        )
    end
