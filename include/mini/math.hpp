#pragma once
#include <mini/string.hpp>

namespace mini {
    // Returns the absolute value of a number.
    template<typename T>
    T abs(T value) {
        return value < 0 ? -value : value;
    }

    // Returns the square of a number.
    template<typename T>
    T square(T value) {
        return value * value;
    }

    // Returns the cube of a number.
    template<typename T>
    T cube(T value) {
        return value * value * value;
    }

    // Returns the factorial of a number.
    template<typename T>
    T factorial(T value) {
        T result = 1;
        for (T i = 1; i <= value; ++i) {
            result *= i;
        }
        return result;
    }

    // Returns the greatest common divisor (GCD) of two numbers.
    template<typename T>
    T gcd(T a, T b) {
        while (b != 0) {
            T temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    // Returns the least common multiple (LCM) of two numbers.
    template<typename T>
    T lcm(T a, T b) {
        return (a / gcd(a, b)) * b;
    }

    // Returns the power of a number raised to an exponent.
    template<typename T>
    T power(T base, T exponent) {
        T result = 1;
        for (T i = 0; i < exponent; ++i) {
            result *= base;
        }
        return result;
    }

    // Returns True if two numbers are equal, False otherwise.
    template<typename T>
    bool equal(T a, T b) {
        return a == b;
    }

    // Returns True if the first number is greater than the second, False otherwise.
    template<typename T>
    bool greater(T a, T b) {
        return a > b;
    }
    
    // Returns True if the first number is less than the second, False otherwise.
    template<typename T>
    bool less(T a, T b) {
        return a < b;
    }

    // Returns True if the first number is greater than or equal to the second, False otherwise.
    template<typename T>
    bool greater_equal(T a, T b) {
        return a >= b;
    }

    // Returns True if the first number is less than or equal to the second, False otherwise.
    template<typename T>
    bool less_equal(T a, T b) {
        return a <= b;
    }

    // Returns True if a number is even, False otherwise.
    template<typename T>
    bool is_even(T value) {
        return value % 2 == 0;
    }

    // Returns True if a number is odd, False otherwise.
    template<typename T>
    bool is_odd(T value) {
        return value % 2 != 0;
    }

}