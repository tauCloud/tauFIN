# Follow a UDP exchange in memory

[简体中文](README.zh-CN.md) · [Home](../../README.md) · [API guide](../../API.md) · [Source](udp.cpp)

[The program](udp.cpp) creates two independent stacks and sends `hello` through each, first with IPv4 and then with IPv6. You will see who produces the reply and why two minutes of simulated time pass almost instantly. All packets stay in memory. The process opens no sockets or devices and leaves system routes alone.

## 1. Build a standalone example

On Linux or macOS, use Xmake 3 or later, a POSIX shell and a C++23 compiler with `std::expected`. Start at the root of a fresh tauFIN checkout. Xmake builds the three archives. The `c++` command links the example against them. Use the same compiler and standard library for both steps.

```sh
xmake f -c -m release -o build-tutorial --tests=n -y
xmake build -y tau_tun
libdir=$(dirname "$(find build-tutorial -type f -name libtau_tun.a -print -quit)")
c++ -std=c++23 -Iinclude docs/tutorial/udp.cpp -L"$libdir" \
    -ltau_tun -ltau_net -ltau_endpoint -o build-tutorial/fin-udp
./build-tutorial/fin-udp
```

You should see the service endpoint first on each reply line. The program verifies addresses, ports, payload and the session ID in the close event. A failed check ends the program with an error.

```text
192.0.2.2:9000 -> 192.0.2.1:40000  hello
udp_closed at 120s
[2001:db8::2]:9000 -> [2001:db8::1]:40000  hello
udp_closed at 120s
```

## 2. Trace one datagram

![The four calls that move the datagram through the stack and back](../diagrams/stack.svg)

| Step | What changes |
|---|---|
| 1 · `input` | `build_udp` has already produced an IP packet containing `hello`. The stack accepts this packet and its timestamp, opens a UDP session and queues an event. |
| 2 · `pop_event` | The application receives `udp_datagram`. It sees both endpoints, a session ID and the five payload bytes. |
| 3 · `udp_send` | The example chooses to echo the bytes. It swaps the endpoints so the original sender receives the reply. |
| 4 · `pop_output` | The application takes a complete IP packet from the output queue. It keeps this buffer alive while `parse_ip` and `parse_udp` inspect the reply. |

**Try predicting the output.** Which port appears on the left if you change the service port? Which side keeps port `40000`? Follow `event->source` and `event->destination` through [the call to `udp_send`](udp.cpp).

## 3. Run the clock forward

The exchange starts at `time_point{}`. With a single idle UDP session, the next deadline is its expiry. Calling `advance(*deadline)` runs that timer. The close event arrives at 120 simulated seconds. The application never sleeps.

Now change the destination port to `53` in a copy of the source. Stay in the same shell so `libdir` still points to the archives.

```sh
sed 's/9000/53/g' docs/tutorial/udp.cpp > build-tutorial/timer.cpp
c++ -std=c++23 -Iinclude build-tutorial/timer.cpp -L"$libdir" \
    -ltau_tun -ltau_net -ltau_endpoint -o build-tutorial/fin-timer
./build-tutorial/fin-timer
```

Both runs should now say `udp_closed at 10s`. The first destination port selects `udp_config::dns_idle_timeout`. The payload is still `hello`. No DNS query leaves the process.

## 4. Apply this to an event loop

The example has one tiny packet and a single timer. In an application, drain both queues until empty after handling input, timers or replies. A large reply may generate several packets. Schedule the earliest deadline and read it again after `advance`, because a timer may have moved. Use one thread at a time for each stack.

**Build trouble?** If the linker cannot find the archives, run `find build-tutorial -name 'libtau*.a'`. Verify that all three archives are in the same platform, architecture and mode directory. If `std::expected` is missing, check the compiler and standard library used by `c++`.

Next · [Stack and timers](../../include/tau/tun/stack.hpp) · [Packet views](../../include/tau/tun/packet.hpp) · [More simulated exchanges](../../tests/stack_tests.cpp) · [Device integration](../../API.md)
