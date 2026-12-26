# tauFIN 0.1.0 Alpha 2

Use the address codecs on their own, add interface routing, or integrate a native TUN adapter with the dual-stack userspace packet engine. FIN has no PACE dependency.

## Changes since Alpha 1

- Include `net/endpoint.lua` and depend on `tau_endpoint` to parse endpoints and prefixes and normalize numeric IP addresses. This target requires no route or device implementation.
- `tau::tun::ip_prefix` is now declared in `<tau/tun/address.hpp>`. Existing includes of `<tau/tun/device.hpp>` continue to work.
- `tau_net` adds interface routing. `tau_tun` adds the packet engine and device drivers. Rebuild all three archives together when upgrading. Device access requires appropriate privileges and Windows requires Wintun.
- The repository now follows PACE's clang-format rules.

Install the complete package with `add_requires("taufin 0.1.0-alpha.2.1")` from tauCloud/tauRepo and `add_packages("taufin")`. The license remains MIT.

## Build from source

Use Xmake 3 and a C++23 compiler. From the tauFIN directory run

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
```

Verify the source bundle against `SHA256SUMS`. Interfaces and configuration may change before stable release. [Build and integration guide](https://github.com/tauCloud/tauFIN/blob/v0.1.0-alpha.2/README.md).

[All changes since Alpha 1](https://github.com/tauCloud/tauFIN/compare/v0.1.0-alpha.1...v0.1.0-alpha.2)
