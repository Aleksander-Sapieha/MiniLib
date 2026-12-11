#include <mini/input.hpp>

namespace mini {
    mini::String input(mini::String prompt) {
        write(1, prompt.data(), prompt.size());
        mini::String result;
        char c;
        while (read(0, &c, 1) == 1 && c != '\n') {
            result.append(&c);
        }
        return result;
    }
}