target("test")
    set_default(false)
    set_kind("binary")
    add_files("*.cpp")
    add_files("*/*.cpp")
    add_files("*/*/*.cpp")
    add_deps("jvl")

