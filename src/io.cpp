#include "mini/io.hpp"

#include "syscall.hpp"

namespace mini {

isize read(int fd, void* buffer, usize size) {
    return detail::syscall3(
        0,
        static_cast<usize>(fd),
        reinterpret_cast<uptr>(buffer),
        size);
}

isize write(int fd, const void* buffer, usize size) {
    return detail::syscall3(
        1,
        static_cast<usize>(fd),
        reinterpret_cast<uptr>(buffer),
        size);
}

isize write_all(int fd, const void* buffer, usize size) {
    if (size == 0) {
        return 0;
    }
    if (buffer == nullptr) {
        return -14;
    }
    if (size > (static_cast<usize>(-1) >> 1)) {
        return -22;
    }

    const auto* bytes = static_cast<const u8*>(buffer);
    usize written = 0;
    while (written < size) {
        const isize result = write(fd, bytes + written, size - written);
        if (result == -4) {
            continue;
        }
        if (result <= 0) {
            return result == 0 ? -5 : result;
        }
        written += static_cast<usize>(result);
    }
    return static_cast<isize>(written);
}

}
