# tauFIN

[English](README.md) · 简体中文　|　[动手教程](docs/tutorial/README.zh-CN.md) · [API 导读](API.zh-CN.md) · [版本说明](RELEASE_NOTES.md)

**Framework for IP Networking · IP 网络开发框架**

tauFIN 是一个处理 IPv4 和 IPv6 的 C++23 库。可以单独解析地址，在内存中处理 IP 包，或把原生 TUN 设备接入应用的事件循环。运行时无需 PACE 或其他第三方包。

[0.1.0 Alpha 2](RELEASE_NOTES.md) 为测试预览版。另见 [Alpha 1 发布记录](https://github.com/tauCloud/tauFIN/releases/tag/v0.1.0-alpha.1)。

## 选择构建目标

| 要做的事 | Xmake 目标 | 从这里开始 |
|---|---|---|
| 解析端点、地址前缀，规范化 IP 文本 | `tau_endpoint` | [端点](include/tau/net/endpoint.hpp) · [前缀](include/tau/tun/address.hpp) |
| 查询接口或跟踪路由变化 | `tau_net` | [路由 API](include/tau/tun/route.hpp) |
| 处理 IP、ICMP、UDP 和 TCP，或使用原生 TUN 设备 | `tau_tun` | [协议栈](include/tau/tun/stack.hpp) · [设备](include/tau/tun/device.hpp) |

表中每个目标都包含上方目标的能力。只需处理地址时，在上层项目中引入 [net/endpoint.lua](net/endpoint.lua)，依赖 `tau_endpoint` 即可。只有 `tau_tun` 提供 TUN 设备实现。创建设备通常需要额外权限，在 Windows 上使用设备还需准备 Wintun。

## 体验用户态协议栈

[在内存中完成一次 UDP 收发](docs/tutorial/README.zh-CN.md)，用模拟时钟立即观察两分钟后的会话回收。实验不需要套接字、设备或管理员权限。

![应用传入数据包与时间，处理协议栈事件并取走待发送的数据包。](docs/diagrams/stack.svg)

`tau::tun::stack` 由应用驱动。调度、数据包传输和通信授权都由应用负责。接入网卡之前，可以先用字节缓冲区验证同一套处理逻辑。

## 构建与测试

在仓库根目录使用 Xmake 3 或更高版本和 C++23 编译器执行下列命令。测试目标使用 doctest。

```sh
xmake f -c -m debug -y
xmake build -a -y
xmake test
```

[中文 API 导读](API.zh-CN.md)介绍事件循环、平台差异和测试入口，[完整英文参考](API.md)给出更多细节。升级时请一并重建三个静态库。`tau::tun::ip_prefix` 现在定义在 `<tau/tun/address.hpp>`，仍可通过 `<tau/tun/device.hpp>` 引入。已有的 TIDE 命名空间别名保留原端点 API。

## 许可与来源

本项目采用 [MIT 许可](LICENSE)。最初从 [tauEDGE 的 bf26abe 提交](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)拆出。早期发布版本沿用原有许可条款。
