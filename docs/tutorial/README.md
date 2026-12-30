# The gateway got my UDP message. Where is the reply?

[简体中文](README.zh-CN.md) · [Home](../../README.md) · [Example code](udp.cpp)

You’re adding a connection check to a handheld scanner. When the operator taps **Test**, the scanner sends `hello` and expects the same five bytes back. The gateway logs a request, but the scanner times out. Where did the message stop?

## Reproduce the wait

From the tauFIN repository root, run this with Xmake 3 and a C++23 compiler. The first run builds the example. It simulates both ends in memory. You need no scanner, network setup or administrator access.

```sh
cd docs/tutorial
xmake run -P . udp receive
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    none
```

Read the first line from left to right. The scanner used port `40000` to contact the gateway’s test service on `9000`. The program prints that line only after FIN has delivered `hello` to the application. The second line means the application has no packet to send back.

## Let the application answer

Stay in `docs/tutorial`. Keep both addresses and ports, changing only the last word of the command.

```sh
xmake run -P . udp reply
```

```text
request  192.0.2.1:40000 -> 192.0.2.2:9000  hello
reply    192.0.2.2:9000 -> 192.0.2.1:40000  hello
```

The reply now travels **from `9000` back to `40000`**. The scanner is waiting on the same port it used to send. If ten scanners contact the same service, each answer must go to the sender of that particular request.

Why add an explicit reply? The button needs an echo. A scan submission might need an order number or an error message instead. The application knows which response to choose. FIN builds the packet for that choice.

## Find the decision in the code

![The four calls that move the datagram through the stack and back](../diagrams/stack.svg)

In [udp.cpp](udp.cpp), both runs start by giving the stack a complete IP packet. The application then takes the message out of the event queue.

```cpp
net.input(request, start);
auto event = net.pop_event();
```

The `receive` run checks for output here and finds none. The `reply` run also makes these two calls, shown without the error checks.

```cpp
net.udp_send(event->destination, event->source, event->payload, start);
auto packet = net.pop_output();
```

The first two arguments are in reverse order because the service is now the sender. `event->payload` holds `hello`. The result of `pop_output()` includes the IP and UDP headers as well. The example reads that packet back and checks the addresses, ports and bytes.

**What to check in a real gateway** · If you see the request but no reply, check whether the application called `udp_send` and whether it returned `true`. If a correct reply is already in the output queue, check that your event loop took it out and wrote it to the device. The in-memory example ends at that queue.

<details>
<summary>What happens when the scanner stays silent?</summary>

A gateway needs to know when it can release per-device state. Run the same exchange and let the example advance the clock to the next timer.

```sh
xmake run -P . udp idle
```

The last line reads `udp_closed at 120s`. You can associate this event with the request using its `connection` ID. The program jumps forward in simulated time, so you do not wait two minutes.

For comparison, let the first message go to port `53`.

```sh
xmake run -P . udp dns
```

The timer now fires at `10s`. The first destination port selects the shorter DNS idle timeout. The message is still `hello` and no real DNS request is sent.

</details>

<details>
<summary>How does this look with IPv6?</summary>

```sh
xmake run -P . udp ipv6
```

```text
request  [2001:db8::1]:40000 -> [2001:db8::2]:9000  hello
reply    [2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
```

Look just beyond the closing bracket for the port. The direction of the reply stays the same.

</details>

<details>
<summary>What does Xmake build?</summary>

Running `xmake run -P .` from `docs/tutorial` selects a [separate Xmake project](xmake.lua) with its own configuration and build directory. It links [udp.cpp](udp.cpp) to `tau_tun` and leaves your root build configuration alone. If the compiler reports a missing `std::expected`, check that your compiler and standard library both support C++23.

</details>

Next · [Connect a real device to the event loop](../../API.md) · [Read the simulated session tests](../../tests/stack_tests.cpp)
