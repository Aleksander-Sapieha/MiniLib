#pragma once

#include <mini/types.hpp>

#include <mini/syscall.hpp>

namespace mini {

    constexpr int stdin_fd = 0;
    constexpr int stdout_fd = 1;
    constexpr int stderr_fd = 2;

    // Syscall results are byte counts or negative Linux errno values.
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
        usize total_written = 0;
        while (total_written < size) {
            isize written = write(fd, static_cast<const char*>(buffer) + total_written, size - total_written);
            if (written < 0) {
                return written;
            }
            total_written += static_cast<usize>(written);
        }
        return static_cast<isize>(total_written);
    }

}
