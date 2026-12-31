# tauFIN

[English](README.md) · 简体中文 · [API 导读](API.zh-CN.md) · [版本说明](RELEASE_NOTES.md)

处理 IPv4 和 IPv6 的 C++23 库。可以只解析地址，可以在内存里收发 IP 包，也可以接上真实的 TUN 设备。运行时没有第三方依赖。

![三个库逐层包含。tau_endpoint 处理地址、端口和前缀，tau_net 增加网络接口和路由变化，tau_tun 增加 IP、ICMP、UDP、TCP 协议栈和 TUN 设备。](docs/diagrams/targets.zh-CN.svg)

外层的库包含内层的全部功能，按需要选一个链接：

| 要做的事 | Xmake 目标 | 头文件 |
|---|---|---|
| 解析地址、端口和前缀 | `tau_endpoint` | [endpoint.hpp](include/tau/net/endpoint.hpp) · [address.hpp](include/tau/tun/address.hpp) |
| 查询网络接口，跟踪路由变化 | `tau_net` | [route.hpp](include/tau/tun/route.hpp) |
| 收发 IP 包，使用 TUN 设备 | `tau_tun` | [stack.hpp](include/tau/tun/stack.hpp) · [device.hpp](include/tau/tun/device.hpp) |

## 构建

需要 Xmake 3 和 C++23 编译器，在仓库根目录运行：

```sh
xmake f -c -m debug -y
xmake build -a -y
xmake test
```

只要地址解析时，在自己的工程里引入 [net/endpoint.lua](net/endpoint.lua)，再依赖 `tau_endpoint`。

协议栈不会自己开线程，也不碰网络，由你的程序喂给它数据包和时间，所以不需要设备或管理员权限就能测试。[用内存收发一个 UDP 包](docs/tutorial/README.zh-CN.md)只要几分钟。接入真实设备时看 [API 导读](API.zh-CN.md#设备接入)，创建 TUN 设备通常需要管理员权限，Windows 上还需要 Wintun。

当前是 [0.1.0 Alpha 2](RELEASE_NOTES.md) 测试预览版。升级时请一起重新编译三个静态库。

## 许可

[MIT](LICENSE)。代码最初拆分自 [tauEDGE bf26abe](https://github.com/tauCloud/tauEDGE/tree/bf26abeb8a3093207a5defbce70d31a6b39485a6)，更早发布的内容沿用原有条款。
