#include <mini/string.hpp>
#include <mini/output.hpp>
#include <mini/math.hpp>
#include <mini/converts.hpp>

int main() {  
    mini::println("Hello, world!");
    mini::println(mini::int_to_string(mini::abs(-5)));
    mini::println(mini::int_to_string(mini::square(4)));
    mini::println(mini::int_to_string(mini::cube(3)));
    mini::println(mini::int_to_string(mini::factorial(5)));
    mini::println(mini::int_to_string(mini::gcd(12, 18)));
    mini::println(mini::int_to_string(mini::lcm(12, 18)));
    mini::println(mini::int_to_string(mini::power(2, 3)));
    mini::println(mini::bool_to_string(mini::equal(5, 5)));
    mini::println(mini::bool_to_string(mini::greater(10, 5)));
    mini::println(mini::bool_to_string(mini::less(3, 7)));
    mini::println(mini::bool_to_string(mini::greater_equal(10, 10)));
    mini::println(mini::bool_to_string(mini::less_equal(5, 10)));
    mini::println(mini::bool_to_string(mini::is_even(4)));
    mini::println(mini::bool_to_string(mini::is_odd(7)));
}
