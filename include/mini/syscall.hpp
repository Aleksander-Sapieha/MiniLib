#pragma once

#include "mini/types.hpp"

namespace mini::detail {

inline isize syscall3(usize number, usize arg1, usize arg2, usize arg3) {
    isize result;
    asm volatile(
        "syscall"
        : "=a"(result)
        : "a"(number), "D"(arg1), "S"(arg2), "d"(arg3)
        : "rcx", "r11", "memory");
    return result;
}

inline isize syscall6(
    usize number,
    usize arg1,
    usize arg2,
    usize arg3,
    usize arg4,
    usize arg5,
    usize arg6) {
    register usize r10 asm("r10") = arg4;
    register usize r8 asm("r8") = arg5;
    register usize r9 asm("r9") = arg6;
    isize result;
    asm volatile(
        "syscall"
        : "=a"(result)
        : "a"(number), "D"(arg1), "S"(arg2), "d"(arg3), "r"(r10), "r"(r8), "r"(r9)
        : "rcx", "r11", "memory");
    return result;
}

inline bool syscall_failed(isize result) {
    return static_cast<uptr>(result) >= static_cast<uptr>(-4095);
}

}
