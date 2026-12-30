# 网关收到了 UDP 消息，设备为什么还在等？

[English](README.md) · [首页](../../README.zh-CN.md) · [示例源码](udp.cpp)

你在给手持扫码器做一个“测试连接”按钮。点一下，扫码器就发出 `hello`，等网关把这五个字节原样送回来。现在网关日志里有请求，屏幕上却一直显示“等待回复”。消息走到了哪一步？

## 先看消息停在哪里

在 tauFIN 仓库根目录执行下面的命令，需要 Xmake 3 和 C++23 编译器。首次运行会自动编译。两端都在内存里模拟，不需要真实扫码器、网络配置或管理员权限。

```sh
cd docs/tutorial
xmake run -P . udp receive
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    none
```

第一行从左往右读。扫码器从 `40000` 端口发出消息，目标是网关的 `9000` 测试端口。只有应用从 FIN 取到了 `hello`，示例才会打印这一行。第二行说明此时没有可以发回去的包。

## 让应用回一条消息

留在 `docs/tutorial` 目录。两端的地址和端口都不用改，只换命令的最后一个词。

```sh
xmake run -P . udp reply
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    192.0.2.2:9000 -> 192.0.2.1:40000  hello
```

注意第二行，回复**从 `9000` 返回 `40000`**。扫码器就在自己发消息的端口上等。即使十台扫码器同时访问 `9000`，网关也要把每条回复送回对应的那台设备。

为什么要手动回一条？测试按钮要的是原样回显，真正提交扫码结果时，要返回的可能是订单号，也可能是错误提示。回复什么由应用决定，FIN 负责把它装进包里。

## 沿着代码走一遍

![一次收发所需的四个调用，以及应用驱动的定时器](../diagrams/stack.svg)

打开 [udp.cpp](udp.cpp)。两次运行都先把完整的 IP 包交给协议栈，再由应用取出一条收到消息的通知。

```cpp
net.input(request, start);
auto event = net.pop_event();
```

`receive` 在这里检查输出，发现队列为空。`reply` 还会继续执行下面两个调用。为方便阅读，片段省略了错误检查。

```cpp
net.udp_send(event->destination, event->source, event->payload, start);
auto packet = net.pop_output();
```

前两个参数把收发双方调了个头，原来的目标服务现在是发送方。`event->payload` 里只有 `hello`。从 `pop_output()` 取出的包还带有 IP 和 UDP 头。示例重新解析这个包，逐项核对地址、端口和消息内容。

**排查真实网关时**，如果有请求却没回复，先看应用有没有调用 `udp_send`，返回值是否为 `true`。如果输出队列里已经有正确的包，就继续检查事件循环有没有把包取走并写回设备。本次模拟只验证到输出队列这一步。

<details>
<summary>扫码器一直不再发消息，会话什么时候释放？</summary>

网关需要知道何时可以释放这台设备占用的会话状态。再做一次回显，让示例把模拟时钟推进到下一个定时器到期的时刻。

```sh
xmake run -P . udp idle
```

最后一行是 `udp_closed at 120s`。通过事件中的 `connection` 编号就能找到该释放的会话。这里推进的是模拟时间，无需真的等待两分钟。

再把首条消息的目标端口改为 `53` 做个对照。

```sh
xmake run -P . udp dns
```

这次会话在 `10s` 时释放。首个目标端口让 FIN 选用了较短的 DNS 空闲时限。内容仍是 `hello`，不会真的发出 DNS 请求。

</details>

<details>
<summary>换成 IPv6，怎样读出地址和端口？</summary>

```sh
xmake run -P . udp ipv6
```

```text
request  [2001:db8::1]:40000 -> [2001:db8::2]:9000  hello
reply    [2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
```

方括号里是 IPv6 地址，右括号之后是端口。应答仍然回到扫码器的 `40000` 端口。

</details>

<details>
<summary>这条命令构建了什么？</summary>

在 `docs/tutorial` 下使用 `-P .` 会选择[独立的 Xmake 工程](xmake.lua)，使用自己的配置和构建目录。它把 [udp.cpp](udp.cpp) 与 `tau_tun` 链接，保留仓库根目录原有的构建配置。如果提示找不到 `std::expected`，请核对编译器和标准库是否都支持 C++23。

</details>

下一步 · [将真实设备接入事件循环](../../API.zh-CN.md#设备接入) · [查看模拟会话测试](../../tests/stack_tests.cpp)
