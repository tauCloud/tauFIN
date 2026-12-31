# tauFIN API 导读

[English reference](API.md) · [tauFIN](README.zh-CN.md) · [内存收发示例](docs/tutorial/README.zh-CN.md)

[地址与路由](#地址与路由) · [事件循环](#事件循环) · [会话处理](#会话处理) · [设备接入](#设备接入) · [验证](#验证)

## 地址与路由

| 想解决的问题 | 调用 | 示例或约束 |
|---|---|---|
| 解析本机监听地址 | [`tau::net::parse_listen`](include/tau/net/listen.hpp) | `[::]:0/udp` 有效。主机部分要求 IP 字面量，端口允许为 0。 |
| 保留目标域名 | [`tau::net::parse_destination`](include/tau/net/endpoint.hpp) | `example.com:443` 保留域名，由应用决定如何解析。 |
| 比较地址文本 | [`tau::net::same_host`](include/tau/net/normalize.hpp) | 可识别同一 IP 的不同写法，例如 `::1` 和 `0:0::1`。 |
| 判断某个地址是否属于前缀 | [`tau::tun::ip_prefix`](include/tau/tun/address.hpp) | `192.0.2.7/24` 的 `network()` 返回 `192.0.2.0/24`，`contains()` 检查归属。 |
| 观察出口变化 | [`tau::tun::route_monitor`](include/tau/tun/route.hpp) | 发生变化后重新查询 `default_interface()`。 |

前四项只需要 `tau_endpoint`，路由监控使用 `tau_net`。解析函数返回 `std::expected` 或 `std::optional` 时，读取值之前先检查结果。

## 事件循环

`tau::tun::stack` 接受 IP 数据包和时间戳，由调用方安排读写和唤醒。单个实例同一时间只由一个线程操作。可先使用[内存收发示例](docs/tutorial/README.zh-CN.md)验证流程。

![应用交入 IP 包，协议栈产生事件，应用给出应答并取走输出包](docs/diagrams/stack.zh-CN.svg)

1. 用 `input(packet, now)` 传入一个完整的 IP 包。时间采用 `tau::tun::clock` 对应的单调时钟。
2. 循环调用 `pop_event()`，处理所有待办事件。事件携带会话信息，UDP 事件还携带消息内容。
3. 完成输入、定时器或应用响应处理后，通过 `pop_output()` 逐包取出待发送数据。`parse_ip` 和 `parse_udp` 返回的视图引用原缓冲区，使用期间不要释放或回收它。
4. 根据 `next_deadline()` 安排唤醒。到期后调用 `advance(now)`，再次处理事件与输出，再查询下一个截止时间。某个定时器可能已经推迟，因此一次唤醒也可能没有事件。

接口定义见 [stack.hpp](include/tau/tun/stack.hpp) 和 [packet.hpp](include/tau/tun/packet.hpp)。

## 会话处理

**UDP**　设备侧地址和端口相同的报文共用会话。`udp_datagram` 的 `source` 表示设备侧发送方，`destination` 表示原始目标。回复时可按教程交换两端位置，调用 `udp_send` 并检查返回值。

默认空闲时限为 120 秒。首个目标端口为 53 时使用 10 秒。空闲超时或达到会话上限导致回收时，会产生 `udp_closed`。应用显式调用 `udp_close` 后不会再收到这个事件。通信授权由应用负责。

**TCP**　协议栈在本地终止 TCP。默认收到 `tcp_incoming` 后，由应用决定接受还是拒绝。启用 `auto_accept` 时，应用仍会收到该事件。

| 事件 | 处理方式 |
|---|---|
| `tcp_established` | 握手完成，可以发送数据。 |
| `tcp_readable` | 调用 `tcp_receive` 直到返回 0，再用 `tcp_eof` 区分暂时无数据和对端发送结束。 |
| `tcp_writable` | 上次 `tcp_send` 只接受了部分数据时，继续发送剩余字节。 |
| `tcp_closed` | 连接结束，释放应用层关联状态。 |

## 设备接入

| 平台 | 接口来源 | 需要注意的事项 |
|---|---|---|
| Linux | `device::create` | 创建设备需要相应权限，常见要求为 `CAP_NET_ADMIN`。 |
| macOS、FreeBSD | `device::create` | 使用系统提供的虚拟接口。 |
| Windows | `device::create` | 运行时另行提供 Wintun。 |
| Android、iOS | `device::adopt` | 由系统 VPN 框架配置接口。根据描述符所有权设置 `take_ownership`。 |

将 `wait_handle()` 注册到应用的事件循环。可读时反复调用 `read()`，直至返回 `operation_would_block`。`message_size` 表示缓冲区太小，该包已丢弃。写入时队列也可能已满，`write_batch()` 返回实际写入的包数，应按此计数处理剩余包。

更多细节见[设备头文件](include/tau/tun/device.hpp)、[平台和 DNS 说明](API.md#dns)与[路由管理](API.md#full-tunnel)。

## 验证

- [端点测试](tests/endpoint_tests.cpp)覆盖监听文本、IPv4 映射和前缀归属。
- [协议栈测试](tests/stack_tests.cpp)使用模拟时间验证会话、分片和协议状态。
- [测试说明](API.md#tests)区分普通单元测试与需要系统权限的设备实验。后者会更改网络设置。
- [性能记录](API.md#performance)区分内存中两个协议栈之间的吞吐与包含真实设备、内核路径的吞吐。
