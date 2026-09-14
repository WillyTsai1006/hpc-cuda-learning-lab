#include "reduction.hpp"

#include <exception>
#include <iostream>
#include <vector>

int main() {
    const std::vector<double> values(1 << 20, 1.0);

    try {
        const ReductionResult serial = run_serial_sum(values);
        const ReductionResult parallel = run_openmp_sum(values, 4);

        std::cout << "serial_sum=" << serial.sum << "\n";
        std::cout << "parallel_sum=" << parallel.sum << "\n";
        std::cout << "serial_ms=" << serial.elapsed_ms << "\n";
        std::cout << "parallel_ms=" << parallel.elapsed_ms << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成 serial baseline，再加入 OpenMP。\n";
        return 2;
    }

    return 0;
}
