-- Run the in-memory example in its own project so the host build stays unchanged.
set_project("taufin-udp-example")
set_xmakever("3.0.0")
set_languages("cxx23")
includes("../..")

target("udp")
    set_kind("binary")
    add_files("udp.cpp")
    add_deps("tau_tun")
target_end()
