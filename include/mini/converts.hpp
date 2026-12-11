#pragma once
#include <mini/string.hpp>

namespace mini {
    // Converts an integer to a string.
    template<typename T>
    String int_to_string(T value) {
        bool is_negative = value < 0;
        if (is_negative) {
            value = -value;
        }

        String result;
        do {
            char digit[] = {
                static_cast<char>('0' + (value % 10)),
                '\0'
            };
            result = String(digit) + result;
            value /= 10;
        } while (value > 0);

        if (is_negative) {
            result = String("-") + result;
        }

        return result;
    }

    // Converts a boolean to a string.
    String bool_to_string(bool value) {
        return value
            ? String("true")
            : String("false");
    }
}

