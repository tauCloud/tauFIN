# 用内存收发一个 UDP 包

[English](README.md) · [tauFIN](../../README.zh-CN.md) · [示例源码](udp.cpp)

`tau::tun::stack` 是一个用户态协议栈。它不读写网卡，由你的程序交入收到的 IP 包，再取走要发送的 IP 包。这一页用示例程序走一遍，两端都在内存里模拟，不需要网络和管理员权限。

![应用用 input 交入 IP 包，用 pop_event 取事件，用 udp_send 回复，用 pop_output 取走待发送的包。](../diagrams/stack.zh-CN.svg)

## 收到消息

需要 Xmake 3 和 C++23 编译器，第一次运行会自动编译。

```sh
cd docs/tutorial
xmake run -P . udp receive
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    none
```

对应的代码是前两步，交入一个完整的 IP 包，再取出事件：

```cpp
net.input(request, start);
auto event = net.pop_event();
```

事件里有收发双方的地址和内容 `hello`。协议栈只负责拆包，不会自动回复，所以 `reply` 是 `none`。

## 发出回复

```sh
xmake run -P . udp reply
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    192.0.2.2:9000 -> 192.0.2.1:40000  hello
```

这次多了后两步。下面省略了错误检查，完整写法见 [udp.cpp](udp.cpp)。

```cpp
net.udp_send(event->destination, event->source, event->payload, start);
auto packet = net.pop_output();
```

回复时收发地址要对调，原来的目标现在是发送方。`pop_output()` 返回的包已经带好 IP 和 UDP 头，可以直接写入设备。

真实程序里收到请求却没有回复时，先看 `udp_send` 有没有被调用、是否返回 `true`，再看事件循环有没有取走输出并写回设备。

## 会话什么时候结束

UDP 没有断开的动作，协议栈靠空闲时间回收会话。示例把时钟直接拨到下一个定时器，不用真的等待：

```sh
xmake run -P . udp idle
```

最后一行是 `udp_closed at 120s`，用事件里的 `connection` 编号就能找到要释放的会话。发往 53 端口的会话按 DNS 处理，空闲时间更短，下面的命令会显示 `10s`：

```sh
xmake run -P . udp dns
```

在自己的程序里，用 `next_deadline()` 得到下次唤醒的时间，到点后调用 `advance(now)`。

## IPv6

代码不用改，只有地址写法不同：

```sh
xmake run -P . udp ipv6
```

```text
request  [2001:db8::1]:40000 -> [2001:db8::2]:9000  hello
reply    [2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
```

`docs/tutorial` 是[独立的 Xmake 工程](xmake.lua)，不影响仓库根目录的构建配置。提示找不到 `std::expected` 时，说明编译器或标准库不支持 C++23。

接入真实设备见 [API 导读](../../API.zh-CN.md#设备接入)。
