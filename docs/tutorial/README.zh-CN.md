# 在内存中跟踪一次 UDP 收发

[English](README.md) · [首页](../../README.zh-CN.md) · [API 导读](../../API.zh-CN.md) · [示例源码](udp.cpp)

[示例程序](udp.cpp)分别用 IPv4 和 IPv6 跑一遍 `hello` 回显。你将看到谁负责生成应答，以及如何在一瞬间观察两分钟后的会话状态。所有数据包都留在内存中。程序无需打开套接字或网卡，也不会改变系统路由。

## 1. 构建独立示例

在 Linux 或 macOS 上准备 Xmake 3 或更高版本、POSIX shell 和支持 `std::expected` 的 C++23 编译器。从全新检出的 tauFIN 根目录开始。Xmake 构建三个静态库，随后由 `c++` 把示例与它们链接。两次编译请使用相同的工具链和标准库。

```sh
xmake f -c -m release -o build-tutorial --tests=n -y
xmake build -y tau_tun
libdir=$(dirname "$(find build-tutorial -type f -name libtau_tun.a -print -quit)")
c++ -std=c++23 -Iinclude docs/tutorial/udp.cpp -L"$libdir" \
    -ltau_tun -ltau_net -ltau_endpoint -o build-tutorial/fin-udp
./build-tutorial/fin-udp
```

应答行左边是服务端，右边是客户端。程序会核对地址、端口、消息内容和关闭事件的会话 ID。任一检查失败都会报错退出。

```text
192.0.2.2:9000 -> 192.0.2.1:40000  hello
udp_closed at 120s
[2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
udp_closed at 120s
```

## 2. 追踪一个数据报

![一次收发所需的四个调用，以及应用驱动的定时器](../diagrams/stack.svg)

| 步骤 | 数据如何变化 |
|---|---|
| 1 · `input` | `build_udp` 已生成包含 `hello` 的 IP 包。协议栈接收包和时间戳，建立 UDP 会话并放入一个事件。 |
| 2 · `pop_event` | 应用取出 `udp_datagram` 事件，得到两端地址和端口、会话 ID 以及 5 字节的消息。 |
| 3 · `udp_send` | 示例选择回显原始消息。应答交换两端的位置，让原发送方收到回复。 |
| 4 · `pop_output` | 应用从输出队列取出完整 IP 包。在 `parse_ip` 和 `parse_udp` 检查应答期间，保存这个包的缓冲区必须保持有效。 |

**先猜再试。** 修改服务端口后，回显行左边的端口会怎样变化？哪一端仍是 `40000`？顺着[源码中的 `udp_send`](udp.cpp) 看 `event->source` 和 `event->destination` 分别放在了什么位置。

## 3. 推进模拟时钟

实验从 `time_point{}` 开始。这个协议栈里只有一个空闲 UDP 会话，下一个截止时间恰好就是它的过期时间。调用 `advance(*deadline)` 后，定时器触发，关闭事件在模拟时间第 120 秒出现。程序无需休眠。

保持同一个终端，让 `libdir` 继续指向刚才的静态库。将源码副本中的目标端口改成 `53` 后重新运行。

```sh
sed 's/9000/53/g' docs/tutorial/udp.cpp > build-tutorial/timer.cpp
c++ -std=c++23 -Iinclude build-tutorial/timer.cpp -L"$libdir" \
    -ltau_tun -ltau_net -ltau_endpoint -o build-tutorial/fin-timer
./build-tutorial/fin-timer
```

两次都应看到 `udp_closed at 10s`。协议栈根据首个目标端口选用 `udp_config::dns_idle_timeout`。消息仍然是 `hello`，整个过程不会发出 DNS 查询。

## 4. 接入事件循环时需要改变什么

实验中只有一个小包和一个定时器。实际应用中，每次处理输入、定时器或应答后，都应持续读取两条队列直到为空。较大的应答可能生成多个包。按最早截止时间安排唤醒，执行 `advance` 后再次查询，因为定时器可能已延期。同一协议栈实例同一时间只由一个线程操作。

**编译遇到问题？** 链接器找不到静态库时，运行 `find build-tutorial -name 'libtau*.a'`。确认三个静态库位于同一个平台、架构与构建模式目录下。如果缺少 `std::expected`，请核对 `c++` 实际使用的编译器和标准库。

继续阅读 · [协议栈与定时器](../../include/tau/tun/stack.hpp) · [报文视图](../../include/tau/tun/packet.hpp) · [更多模拟实验](../../tests/stack_tests.cpp) · [设备集成](../../API.zh-CN.md)
