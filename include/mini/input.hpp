#pragma once
#include <mini/io.hpp>
#include <mini/string.hpp>

namespace mini {
    // Reads a line of input from the user after displaying a prompt.
    // Returns the input as a String.
    String input(const String& prompt) {
        write(stdout_fd, prompt.data(), prompt.size());
        String result;
        char c;
        while (read(stdin_fd, &c, 1) == 1 && c != '\n') {
            result.append_n(&c, 1);
        }
        return result;
    }
}