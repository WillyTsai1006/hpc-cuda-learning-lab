#include "spectral.hpp"

#include <exception>
#include <iostream>
#include <vector>

int main() {
    const std::vector<float> signal{0.0f, 1.0f, 0.0f, -1.0f,
                                    0.0f, 1.0f, 0.0f, -1.0f};

    try {
        const std::vector<float> reconstructed = cufft_round_trip(signal);
        std::cout << "round_trip_max_abs_diff="
                  << max_abs_diff(signal, reconstructed) << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成 cuFFT round trip，再加入頻域濾波。\n";
        return 2;
    }

    return 0;
}
