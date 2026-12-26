# tauFIN

[0.1.0 Alpha 2](RELEASE_NOTES.md) is a testing preview. [Alpha 1 release notes](https://github.com/tauCloud/tauFIN/releases/tag/v0.1.0-alpha.1) remain available.

**Framework for IP Networking**

tauFIN connects virtual network interfaces to a userspace IPv4 and IPv6 stack. Applications can use the packet engine on its own or integrate a native TUN device with their event loop.

## Scope

- Implement TUN devices and platform-specific interface and route configuration.
- Process IP, ICMP, TCP and UDP packets using caller-provided packets and time.
- Keep the packet engine independent of the operating system's I/O loop and third-party networking libraries.

The application chooses how to transport packets and which peers may exchange traffic.

The [API guide](API.md) covers the `tau_tun` target, `tau::tun` namespace, platform setup and fuzz tests. The runtime has no package dependencies. The tests use doctest.

Consumers that only need endpoint parsing, IP normalization and prefixes can include [net/endpoint.lua](net/endpoint.lua) and depend on `tau_endpoint`. The `ip_prefix` type now lives in `<tau/tun/address.hpp>` and remains available from `<tau/tun/device.hpp>`. `tau_net` adds interface routes. `tau_tun` adds the packet engine and device drivers. Only the last target opens TUN devices. The original endpoint API is available through the TIDE namespace aliases.

## Build and test

Use Xmake 3 or later and a C++23 compiler.

```sh
xmake f -m debug -y
xmake build -a
xmake test
```

## Licensing

[MIT](LICENSE).


The first extraction comes from [tauEDGE at bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6). Earlier publications retain their original terms.
