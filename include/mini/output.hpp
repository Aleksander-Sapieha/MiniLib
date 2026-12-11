#pragma once

#include <mini/io.hpp>
#include <mini/string.hpp>

namespace mini {

    namespace detail {

        inline isize write_output(const String& value) {
            return write_all(stdout_fd, value.data(), value.size());
        }

        inline isize write_output(const char* value) {
            usize size = 0;
            while (value[size] != '\0') {
                ++size;
            }
            return write_all(stdout_fd, value, size);
        }

    }

    inline isize print() {
        return 0;
    }

    template<typename First, typename... Rest>
    isize print(const First& first, const Rest&... rest) {
        const isize first_written = detail::write_output(first);
        if (first_written < 0) {
            return first_written;
        }
        const isize rest_written = print(rest...);
        if (rest_written < 0) {
            return rest_written;
        }
        return first_written + rest_written;
    }

    template<typename... Args>
    isize println(const Args&... args) {
        const isize written = print(args...);
        if (written < 0) {
            return written;
        }
        const isize newline_written = write_all(stdout_fd, "\n", 1);
        if (newline_written < 0) {
            return newline_written;
        }
        return written + newline_written;
    }

}