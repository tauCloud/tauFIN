# tauFIN

English · [简体中文](README.zh-CN.md) · [API guide](API.md) · [Release notes](RELEASE_NOTES.md)

A C++23 library for IPv4 and IPv6. Use it to parse addresses, to process IP packets in memory, or to work with a real TUN device. It has no third-party runtime dependencies.

![Three nested libraries. tau_endpoint handles addresses, ports and prefixes. tau_net adds interfaces and route changes. tau_tun adds the IP, ICMP, UDP and TCP stack and TUN devices.](docs/diagrams/targets.svg)

Each outer library includes everything inside it. Link the one you need:

| You want to | Xmake target | Header |
|---|---|---|
| Parse addresses, ports and prefixes | `tau_endpoint` | [endpoint.hpp](include/tau/net/endpoint.hpp) · [address.hpp](include/tau/tun/address.hpp) |
| List interfaces and follow route changes | `tau_net` | [route.hpp](include/tau/tun/route.hpp) |
| Process IP packets or use a TUN device | `tau_tun` | [stack.hpp](include/tau/tun/stack.hpp) · [device.hpp](include/tau/tun/device.hpp) |

## Build

With Xmake 3 and a C++23 compiler, run from the repository root:

```sh
xmake f -c -m debug -y
xmake build -a -y
xmake test
```

If you only need address parsing, include [net/endpoint.lua](net/endpoint.lua) in your project and depend on `tau_endpoint`.

The stack starts no threads and touches no network. Your program feeds it packets and time, so you can test without a device or administrator rights. [Exchange a UDP packet in memory](docs/tutorial/README.md) takes a few minutes. For real devices, see the [API guide](API.md). Creating a TUN device usually needs elevated privileges, and Windows also needs Wintun.

This is [0.1.0 Alpha 2](RELEASE_NOTES.md), a testing preview. Rebuild all three static libraries together when you upgrade.

## License

[MIT](LICENSE). The code was first extracted from [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications keep their original terms.
