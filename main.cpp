#include <iostream>
#include <cstring>
#include <cstdint>

bool Validate(const char* input) {
    if (std::strlen(input) != 8) {
        return false;
    }

    for (uint32_t i = 0; i < 8; ++i) {
        uint8_t c = static_cast<uint8_t>(input[i]);

        if (i % 3 == 0) {
            // Intended character is 'G' (71), 71 * 17 = 1207 = 0x4b7
            // Likely the original binary compares to 0x4b7 instead of 0x4c7
            if (c * 0x11 != 0x4b7) {
                return false;
            }
        }
        else if (i % 3 == 1) {
            if ((c ^ 0x55) != 0x22) {  // c == 'w' (0x77)
                return false;
            }
        }
        else {  // i % 3 == 2
            if (static_cast<int>(c - '0') != static_cast<int>(i)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    char input[32] = { 0 };

    std::cout << "Enter the 8-character key: ";
    std::cin.getline(input, sizeof(input));

    if (Validate(input)) {
        std::cout << "Correct! The flag is: FLAG{Gw2Gw5Gw}" << std::endl;
    }
    else {
        std::cout << "Wrong key!" << std::endl;
    }

    return 0;
}
