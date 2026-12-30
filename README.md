# tauFIN

English · [简体中文](README.zh-CN.md)　|　[Hands-on tutorial](docs/tutorial/README.md) · [API guide](API.md) · [Release notes](RELEASE_NOTES.md)

**Framework for IP Networking**

tauFIN is a C++23 library for IPv4 and IPv6. Parse addresses, process IP packets in memory or connect a native TUN interface to your event loop. The runtime needs no third-party packages and builds independently of PACE.

[0.1.0 Alpha 2](RELEASE_NOTES.md) is a testing preview. See also [Alpha 1](https://github.com/tauCloud/tauFIN/releases/tag/v0.1.0-alpha.1).

## Choose a target

| What you need | Xmake target | Start here |
|---|---|---|
| Parse endpoints and prefixes, normalize numeric addresses | `tau_endpoint` | [Endpoint text](include/tau/net/endpoint.hpp) · [Prefixes](include/tau/tun/address.hpp) |
| Inspect interfaces or follow route changes | `tau_net` | [Route API](include/tau/tun/route.hpp) |
| Process IP, ICMP, UDP and TCP or use a native TUN adapter | `tau_tun` | [Stack](include/tau/tun/stack.hpp) · [Devices](include/tau/tun/device.hpp) |

Each row includes the capabilities above it. For address handling alone, include [net/endpoint.lua](net/endpoint.lua) in the parent project and depend on `tau_endpoint`. Only `tau_tun` implements TUN device access. Creating a device typically requires elevated privileges. Windows device access also requires Wintun.

## Try the packet engine

[Run a UDP exchange in memory](docs/tutorial/README.md) and see a two-minute session expire immediately on a simulated clock. The example needs no sockets, device or administrator access.

![The application supplies packets and time, consumes stack events and handles packets for output.](docs/diagrams/stack.svg)

The `tau::tun::stack` engine leaves scheduling, packet transport and peer authorization to the application. You can test the same logic with byte buffers before connecting an interface.

## Build and test

Run from the repository root with Xmake 3 or later and a C++23 compiler. The test target uses doctest.

```sh
xmake f -c -m debug -y
xmake build -a -y
xmake test
```

The [API guide](API.md) covers the event loop, platform-specific setup, benchmarks and tests. When upgrading, rebuild all three archives together. `tau::tun::ip_prefix` now lives in `<tau/tun/address.hpp>` and remains available through `<tau/tun/device.hpp>`. Existing TIDE namespace aliases preserve the endpoint API.

## License and origin

[MIT](LICENSE). The first extraction came from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.
