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
add_requires("opencv 4.5.3")
add_requires("gtest 1.11.0")
add_requires("spdlog v1.9.1")
add_requires("eigen 3.4.0")
add_requires("nlohmann_json v3.10.0")
add_requires("fmt 8.0.1")
add_requires("cxxopts v3.0.0")
add_requires("libressl 3.4.2")


add_packages("opencv", "gtest", "spdlog", "eigen", "nlohmann_json", "fmt", "cxxopts", "libressl")

-- config debug level
-- one of (debug", "info", "warn", "error", off")
if is_mode("release") then
    add_defines("LOG_LEVEL=\"info\"")
else
    add_defines("LOG_LEVEL=\"debug\"")
end

-- add_vectorexts("avx2")
add_vectorexts("sse2", "sse3", "ssse3")

obj_ext = "*.o"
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

-- include dir
add_includedirs("include/public")
add_includedirs("include/private")

-- install header files
add_installfiles("(include/public/*)", {prefixdir = ""})

target("jvl")
    set_kind("$(kind)")

    add_files("basic/*.cpp",
              "blob/*.cpp",
              "calibration/*.cpp",
              "caliper/*.cpp",
              "color/*.cpp",
              "deeplearning/*.cpp",
              "file/*.cpp",
              "fitting/*.cpp",
              "geometry/*.cpp",
              "identification/*.cpp",
              "image_processing/*.cpp",
              "license/*.cpp",
              "segmentation/*.cpp",
              "utils/*.cpp")

    -- license
    if os.exists("license/README.md") then
        add_files("license/*.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/license/*.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/license/*.o")
        end
    end

    -- caliper
    if os.exists("caliper/README.md") then
        add_files("caliper/*.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/caliper/*.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/caliper/*.o")
        end
    end

    -- identification
    if os.exists("identification/README.md") then
        add_files("identification/*.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/identification/*.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/identification/*.o")
        end
    end

    -- matching
    if os.exists("matching/README.md") then
        add_files("matching/*.cpp")
    else
        if is_plat("windows") then
            add_files("prebuild/$(host)/$(arch)/release/matching/*.obj")
        else
            add_files("prebuild/$(host)/$(arch)/release/matching/*.o")
        end
    end

    after_build(function (target)
        os.trycp("license.json", target:targetdir())
        if is_mode("release") then
            obj_ext = "*.o"
            if is_plat("windows") then
                obj_ext = "*.obj"
            end

            fs_license = os.files(path.join(target:objectdir(), "license", obj_ext))
            fs_caliper = os.files(path.join(target:objectdir(), "caliper", obj_ext))
            fs_identification = os.files(path.join(target:objectdir(), "identification", obj_ext))
            fs_ma = os.files(path.join(target:objectdir(), "matching", obj_ext))
            fs_all = table.join(fs_license, fs_caliper, fs_identification, fs_ma)
            for _, filepath in ipairs(fs_all) do
                out_fp = string.gsub(filepath, path.translate("build/.objs/jvl"), "prebuild")
                os.mkdir(string.gsub(out_fp, path.basename(out_fp) , ""))
                -- print("cp to:", out_fp)
                if is_plat("windows") then
                    local rf = io.open(filepath, "rb")
                    local len = rf:seek("end")
                    rf:seek("set", 0)
                    local data = rf:read(len)
                    data = data:sub(1, 4) .. "0000" .. data:sub(9)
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


target("test")
    set_default(false)
    set_kind("binary")
    add_files("test/*.cpp")
    add_files("test/*/*.cpp")
    add_files("test/*/*/*.cpp")
    add_deps("jvl")


includes("cmd_tools")
