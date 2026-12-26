-- Numeric addresses, prefixes, endpoint text and interface routing without the device or packet stack.
target("tau_endpoint")
    set_kind("static")
    add_files("endpoint.cpp", "listen.cpp")
    add_includedirs("../include", {public = true})
    add_headerfiles("../include/(tau/net/endpoint.hpp)", "../include/(tau/net/listen.hpp)")
target_end()

target("tau_net")
    set_kind("static")
    add_deps("tau_endpoint", {public = true})
    add_files("normalize.cpp", "../src/address.cpp", "../src/prefix.cpp", "../src/route*.cpp")
    add_includedirs("../include", {public = true})
    add_headerfiles("../include/(tau/net/normalize.hpp)", "../include/(tau/tun/address.hpp)",
                    "../include/(tau/tun/device.hpp)", "../include/(tau/tun/route.hpp)")
    if is_plat("macosx") then
        add_frameworks("SystemConfiguration", "CoreFoundation", {public = true})
    end
    if is_plat("windows", "mingw") then
        add_syslinks("iphlpapi", "advapi32", "ws2_32", {public = true})
        add_defines("_WIN32_WINNT=0x0A00")
    end
target_end()
