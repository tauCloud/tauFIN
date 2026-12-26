# tauFIN

**Framework for IP Networking**

tauFIN connects virtual network interfaces to a userspace IPv4 and IPv6 stack. Applications can use the packet engine on its own or integrate a native TUN device with their event loop.

## Scope

- Implement TUN devices and platform-specific interface and route configuration.
- Process IP, ICMP, TCP and UDP packets using caller-provided packets and time.
- Keep the packet engine independent of the operating system's I/O loop and third-party networking libraries.

The application chooses how to transport packets and which peers may exchange traffic.

## Status

This repository is being prepared for extraction. The [current implementation](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6/libs/tau_tun) lives in tauEDGE and can be built separately. No standalone tauFIN package has been published.
