#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

int main() {
    std::ofstream fout("addresses.txt");
    if (!fout) {
        std::cerr << "Failed to open addresses.txt for writing\n";
        return 1;
    }

    std::mt19937 rng(42);
    std::uniform_int_distribution<uint32_t> dist(0u, 0xFFFFFFFFu);
    // hot region (locality) 0x7000_0000 – 0x700F_FFFF
    std::uniform_int_distribution<uint32_t> hot(0x70000000u, 0x700FFFFFu);

    const int N = 1000; // number of addresses
    for (int i = 0; i < N; ++i) {
        uint32_t va = (i % 7 == 0) ? dist(rng) : hot(rng);
        fout << "0x" << std::hex << va << "\n";
    }
    return 0;
}
