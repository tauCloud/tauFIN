#pragma once

// netioapi.h only declares the IP interface and route rows if ws2ipdef.h was visible
// when IP Helper first included it. Keep the Windows SDK prerequisites in this order.
// clang-format off
#include <winsock2.h>
#include <ws2ipdef.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>
#include <netioapi.h>
// clang-format on
