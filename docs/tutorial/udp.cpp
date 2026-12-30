// A UDP exchange on a simulated clock. No sockets, interfaces or system routes.
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

#include <tau/tun/packet.hpp>
#include <tau/tun/stack.hpp>

using namespace tau::tun;

void exchange(const endpoint& client, const endpoint& service)
{
    stack net;
    const time_point start{};
    const std::string_view message = "hello";
    const auto bytes = std::as_bytes(std::span{message});
    std::vector<std::byte> request;
    build_udp(request, client, service, bytes);

    net.input(request, start);
    auto event = net.pop_event();
    if (!event || event->type != stack_event::kind::udp_datagram || event->source != client
        || event->destination != service || !std::ranges::equal(event->payload, bytes))
    {
        throw std::runtime_error("expected one UDP datagram");
    }

    // The application supplies the reply. The stack builds the IP and UDP headers.
    if (!net.udp_send(event->destination, event->source, event->payload, start))
    {
        throw std::runtime_error("reply rejected");
    }
    auto packet = net.pop_output();
    if (!packet)
    {
        throw std::runtime_error("missing reply");
    }
    auto ip = parse_ip(*packet);
    if (!ip || ip->source != service.address || ip->destination != client.address)
    {
        throw std::runtime_error("wrong IP endpoints");
    }
    auto udp = parse_udp(*ip);
    if (!udp || udp->source_port != service.port || udp->destination_port != client.port
        || !std::ranges::equal(udp->payload, bytes))
    {
        throw std::runtime_error("wrong UDP reply");
    }
    std::cout << service.to_string() << " -> " << client.to_string() << "  " << message << '\n';

    // The session sees no more traffic. Jump to the timer without waiting in real time.
    auto deadline = net.next_deadline();
    if (!deadline)
    {
        throw std::runtime_error("missing UDP timer");
    }
    net.advance(*deadline);
    auto closed = net.pop_event();
    if (!closed || closed->type != stack_event::kind::udp_closed || closed->connection != event->connection)
    {
        throw std::runtime_error("expected this UDP session to close");
    }
    std::cout << "udp_closed at " << std::chrono::duration_cast<std::chrono::seconds>(*deadline - start).count()
              << "s\n";
}

int main()
{
    exchange({ip_address::v4(192, 0, 2, 1), 40000}, {ip_address::v4(192, 0, 2, 2), 9000});
    exchange({ip_address::parse("2001:db8::1").value(), 40000}, {ip_address::parse("2001:db8::2").value(), 9000});
}
