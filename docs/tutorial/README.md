# Exchange a UDP packet in memory

[简体中文](README.zh-CN.md) · [tauFIN](../../README.md) · [Example source](udp.cpp)

`tau::tun::stack` is a userspace network stack. It does not read or write a network card. Your program hands it the IP packets it received and takes away the ones to send. This page walks through that with an example that simulates both ends in memory, so you need no network and no administrator rights.

![The application passes a packet to input, reads an event with pop_event, answers with udp_send and takes the outgoing packet with pop_output.](../diagrams/stack.svg)

## Receive a message

You need Xmake 3 and a C++23 compiler. The first run builds the example.

```sh
cd docs/tutorial
xmake run -P . udp receive
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    none
```

This is the first half of the exchange. The program passes in a complete IP packet and takes out an event:

```cpp
net.input(request, start);
auto event = net.pop_event();
```

The event holds both addresses and the content `hello`. The stack unpacks packets but never answers on its own, so `reply` is `none`.

## Send a reply

```sh
xmake run -P . udp reply
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    192.0.2.2:9000 -> 192.0.2.1:40000  hello
```

Two more calls make the difference. Error checks are left out here, and [udp.cpp](udp.cpp) has the full version.

```cpp
net.udp_send(event->destination, event->source, event->payload, start);
auto packet = net.pop_output();
```

The addresses swap places because the original destination is now the sender. The packet from `pop_output()` already has its IP and UDP headers and can be written to a device as is.

If a real program receives a request but sends no reply, check that `udp_send` was called and returned `true`. Then check that your event loop took the output and wrote it to the device.

## When a session ends

UDP has no way to hang up, so the stack drops sessions after they have been idle for a while. The example moves the clock straight to the next timer, so there is nothing to wait for:

```sh
xmake run -P . udp idle
```

The last line is `udp_closed at 120s`. The `connection` ID in the event tells you which session to release. Sessions to port 53 are treated as DNS and time out sooner. This command shows `10s`:

```sh
xmake run -P . udp dns
```

In your own program, `next_deadline()` tells you when to wake up next, and `advance(now)` runs the timers that are due.

## IPv6

The code stays the same. Only the addresses look different:

```sh
xmake run -P . udp ipv6
```

```text
request  [2001:db8::1]:40000 -> [2001:db8::2]:9000  hello
reply    [2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
```

`docs/tutorial` is a [separate Xmake project](xmake.lua) and leaves the build configuration in the repository root alone. If the compiler cannot find `std::expected`, it or its standard library does not support C++23.

To connect a real device, see the [API guide](../../API.md).
