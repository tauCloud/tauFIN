#include <doctest/doctest.h>
#include <tau/net/listen.hpp>
#include <tau/net/normalize.hpp>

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
