#pragma once

#include <mini/types.hpp>
#include <mini/syscall.hpp>

namespace mini {

    isize random_bytes(void* buffer, usize size) {
        if (size == 0) {
            return 0;
        }
        if (buffer == nullptr) {
            return -14;
        }
        if (size > (static_cast<usize>(-1) >> 1)) {
            return -22;
        }

        auto* bytes = static_cast<u8*>(buffer);
        usize filled = 0;
        while (filled < size) {
            const isize result = detail::syscall3(
                318,
                reinterpret_cast<uptr>(bytes + filled),
                size - filled,
                0);
            if (result == -4) {
                continue;
            }
            if (result < 0) {
                return result;
            }
            if (result == 0) {
                return -5;
            }
            filled += static_cast<usize>(result);
        }
        return static_cast<isize>(filled);
    }

}
