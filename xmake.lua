-- project
set_project("jvl")
set_version("0.0.1")

-- set xmake minimum version
set_xmakever("2.5.7")

-- set common flags
set_languages("c++17")
set_warnings("more")

add_rules("mode.debug", "mode.release")

-- add deps
add_requires("opencv 4.6.0")
add_requires("spdlog v1.9.1")
add_requires("eigen 3.4.0")
add_requires("nlohmann_json v3.10.0")
add_requires("fmt 8.0.1")
add_requires("cxxopts v3.0.0")
add_requires("libressl 3.4.2")
if is_arch("aarch64")  then
    add_requires("openssl 1.1.1q")
else
    add_requires("libressl 3.4.2")
end

add_requires("pybind11")
-- add_requires("libtorch v1.12.1")

add_requireconfs("pybind11.python", {version = "3.9", override = true})


add_packages("opencv", "spdlog", "eigen", "nlohmann_json", "fmt", "cxxopts", "libressl", "pybind11")

-- config debug level
-- one of (debug", "info", "warn", "error", off")
if is_mode("release") then
    add_defines("LOG_LEVEL=\"info\"")
else
    add_defines("LOG_LEVEL=\"debug\"")
end

add_defines("_USE_MATH_DEFINES")

obj_ext = "*.o"
if is_arch("x86_64", "i386") then
    -- add_vectorexts("avx2")
    add_vectorexts("sse2", "sse3", "ssse3")

    if is_plat("windows") then
        set_optimize("fastest")
        if is_mode("release") then
            --  /MP /GS- /Qpar /GL /W0 /Gy /Zc:wchar_t- /Gm- /O2 /Ob2 /sdl- /Zc:inline /fp:fast /fp:except- /errorReport:prompt /GF /WX- /Zc:forScope- /GR- /arch:AVX2 /Gr /Oy /Oi /MT /openmp /std:c++14  /nologo /Ot  /diagnostics:column
            add_cxflags("/MP", "/Gs-", "/Qpar", "/Gy", "/Gm-",
            "/fp:fast", "/fp:except-", "/errorReport:prompt", "/GF", "/WX-",
            "/GR-", "/Gr", "/Oy", "/Oi", "/openmp")
            add_ldflags("/LTCG:OFF")
        end
        obj_ext = "*.obj"
    else
        if is_mode("release") then
            set_optimize("fastest")
            add_cxflags("-fopenmp", "-fPIC")
            add_ldflags("-fopenmp")
        else
            add_ldflags("-rdynamic")
            add_cxflags("-fopenmp", "-fPIC")
            add_ldflags("-fopenmp")
        end
    end
end

-- include dir
add_includedirs("src/include/public")
add_includedirs("src/include/private")

-- install header files
add_installfiles("(src/include/public/*)", {prefixdir = ""})

target("jvl")
    set_filename("libjvl$(shell python ./tools/script/get_ext.py)")
    set_kind("$(kind)")

    add_files("src/basic/**.cpp",
              "src/blob/**.cpp",
              "src/calibration/**.cpp",
              "src/caliper/**.cpp",
              "src/color/**.cpp",
              "src/deeplearning/**.cpp",
              "src/file/**.cpp",
              "src/fitting/**.cpp",
              "src/geometry/**.cpp",
              "src/identification/**.cpp",
              "src/image_processing/**.cpp",
              "src/segmentation/**.cpp",
              "src/python_binding/**.cpp",
              "src/core/**.cpp",
              "src/utils/**.cpp")

    -- license
    if os.exists("src/license/README.md") then
        add_files("src/license/**.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/license/**.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/license/**.o")
        end
    end

    -- caliper
    if os.exists("src/caliper/README.md") then
        add_files("src/caliper/**.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/caliper/**.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/caliper/**.o")
        end
    end

    -- identification
    if os.exists("src/identification/README.md") then
        add_files("src/identification/**.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/identification/**.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/identification/**.o")
        end
    end

    -- matching
    if os.exists("src/matching/README.md") then
        add_files("src/matching/**.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/matching/**.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/matching/**.o")
        end
    end

    -- edge_learning
    if os.exists("src/edge_learning/README.md") then
        add_files("src/edge_learning/**.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/edge_learning/**.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/edge_learning/**.o")
        end
    end

    after_build(function (target)
        os.trycp("license.json", target:targetdir())
        if is_mode("release") then
            obj_ext = "**.o"
            if is_plat("windows") then
                obj_ext = "**.obj"
            end

            fs1 = os.files(path.join(target:objectdir(), "src/license", obj_ext))
            fs2 = os.files(path.join(target:objectdir(), "src/caliper", obj_ext))
            fs3 = os.files(path.join(target:objectdir(), "src/identification", obj_ext))
            fs4 = os.files(path.join(target:objectdir(), "src/matching", obj_ext))
            fs5 = os.files(path.join(target:objectdir(), "src/edge_learning", obj_ext))
            fs_all = table.join(fs1, fs2, fs3, fs4, fs5)
            for _, filepath in ipairs(fs_all) do
                out_fp = string.gsub(filepath, path.translate("build/.objs/jvl"), "prebuild")
                os.mkdir(string.gsub(out_fp, path.basename(out_fp) , ""))
                print("cp to:", out_fp)
                if is_plat("xwindows") then
                    local rf = io.open(filepath, "rb")
                    local len = rf:seek("end")
                    rf:seek("set", 0)
                    local data = rf:read(len)
                    --data = data:sub(1, 8) .. "dddd" .. data:sub(13)
                    local wf = io.open(out_fp, "wb")
                    wf:write(data, len)
                    rf:close()
                    wf:close()
                else
                    os.trycp(filepath, out_fp)
                end
            end
        end
    end)


target("license_tool")
    set_kind("binary")
    add_files("tools/license_tool/license_tool.cpp")

    -- license
    if os.exists("src/license/README.md") then
        add_files("src/license/*.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/src/license/*.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/src/license/*.o")
        end
    end
