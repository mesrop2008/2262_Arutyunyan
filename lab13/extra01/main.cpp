#include <iostream>
#include <string>

int main() {
    std::string s_short = "hello";
    std::string s_long = "this is a very long string that exceeds small string optimization buffer";

    std::cout << "short &s_short: " << &s_short << std::endl;
    std::cout << "short &s[0]:    " << static_cast<const void*>(&s_short[0]) << std::endl;

    std::cout << "long  &s_long:  " << &s_long << std::endl;
    std::cout << "long  &s[0]:    " << static_cast<const void*>(&s_long[0]) << std::endl;
    return 0;
}
