#include <doctest/doctest.h>
#include <tau/net/listen.hpp>
#include <tau/net/normalize.hpp>
#include <tau/tun/address.hpp>

TEST_CASE("text listeners preserve family, explicit zero ports and suffixes")
{
    const auto v6 = tau::net::parse_listen("[::]:0/udp");
    REQUIRE(v6);
    CHECK(v6->wildcard());
    CHECK(v6->transport == tau::net::transport::udp);
    CHECK_FALSE(tau::net::parse_listen("localhost:80"));
    CHECK_FALSE(tau::net::parse_listen("127.0.0.1"));
    CHECK_FALSE(tau::net::parse_listen("[::1]:65536"));
    CHECK_FALSE(tau::net::parse_listen("127.0.0.1:0/unix"));
    CHECK(tau::net::same_host("::ffff:127.0.0.1", "127.0.0.1"));
    CHECK(tau::net::parse_destination("localhost:80")->is_domain());
}

TEST_CASE("ip_prefix")
{
    using tau::tun::ip_address;
    using tau::tun::ip_prefix;
    auto prefix = ip_prefix::parse("10.1.2.3/20");
    REQUIRE(prefix);
    CHECK(prefix->length == 20);
    CHECK(prefix->network().to_string() == "10.1.0.0/20");
    CHECK(prefix->contains(*ip_address::parse("10.1.15.255")));
    CHECK_FALSE(prefix->contains(*ip_address::parse("10.1.16.0")));
    CHECK_FALSE(prefix->contains(*ip_address::parse("::1")));
    CHECK(ip_prefix::parse("fd00::1/64")->network().to_string() == "fd00::/64");
    CHECK(ip_prefix::parse("192.0.2.1")->length == 32);
    CHECK(ip_prefix::parse("::")->length == 128);
    CHECK(ip_prefix::parse("0.0.0.0/0")->contains(*ip_address::parse("8.8.8.8")));
    CHECK_FALSE(ip_prefix::parse("10.0.0.0/33"));
    CHECK_FALSE(ip_prefix::parse("10.0.0.0/"));
    CHECK_FALSE(ip_prefix::parse("nope/8"));
}
