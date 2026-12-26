# tauFIN 0.1.0 Alpha 1

Build a native TUN adapter or drive the dual-stack packet engine from an application event loop. The stack accepts packets and timestamps without owning an I/O thread. FIN has no PACE dependency.

- Use `tau_endpoint` for endpoint text, `tau_net` for address and route helpers, and `tau_tun` for the device and packet stack.
- Includes independent stack tests, device tests, benchmarks and fuzz targets. Device access requires the appropriate platform privileges. Windows requires Wintun for device use.
- Install with `add_requires("taufin 0.1.0-alpha.1")` from tauCloud/tauRepo, then `add_packages("taufin")`.

MIT licensed.

## Build from source

Use Xmake 3 and a C++23 compiler. From the tauFIN directory run

```sh
xmake f -c -m release -y
xmake build -a -y
xmake test
```

Verify the source bundle against `SHA256SUMS`. Interfaces and configuration may change before stable release. [Build and integration guide](https://github.com/tauCloud/tauFIN/blob/v0.1.0-alpha.1/README.md).
