#include <cuda_runtime.h>

#include <array>
#include <cstdlib>
#include <iostream>

void check(cudaError_t status, const char* operation) {
    if (status != cudaSuccess) {
        std::cerr << operation << ": " << cudaGetErrorString(status) << '\n';
        std::exit(EXIT_FAILURE);
    }
}

__global__ void increment(int* values) {
    ++values[threadIdx.x];
}

int main() {
    int count = 0;
    check(cudaGetDeviceCount(&count), "cudaGetDeviceCount");
    if (count == 0) {
        std::cerr << "No CUDA devices found\n";
        return EXIT_FAILURE;
    }

    std::cout << "CUDA devices: " << count << '\n';
    for (int device = 0; device < count; ++device) {
        cudaDeviceProp properties{};
        check(cudaGetDeviceProperties(&properties, device), "cudaGetDeviceProperties");
        std::cout << device << ": " << properties.name << ", compute capability "
                  << properties.major << '.' << properties.minor << '\n';
    }
    check(cudaSetDevice(0), "cudaSetDevice");

    constexpr int size = 256;
    constexpr auto bytes = size * sizeof(int);
    std::array<int, size> input{};
    std::array<int, size> output{};
    for (int i = 0; i < size; ++i) {
        input[i] = i - size / 2;
    }

    int* device_values = nullptr;
    check(cudaMalloc(&device_values, bytes), "cudaMalloc");
    check(cudaMemcpy(device_values, input.data(), bytes, cudaMemcpyHostToDevice), "H2D");

    cudaEvent_t start{}, stop{};
    check(cudaEventCreate(&start), "cudaEventCreate(start)");
    check(cudaEventCreate(&stop), "cudaEventCreate(stop)");
    check(cudaEventRecord(start), "cudaEventRecord(start)");
    increment<<<1, size>>>(device_values);
    check(cudaGetLastError(), "increment launch");
    check(cudaEventRecord(stop), "cudaEventRecord(stop)");
    check(cudaEventSynchronize(stop), "cudaEventSynchronize(stop)");

    float kernel_ms = 0.0f;
    check(cudaEventElapsedTime(&kernel_ms, start, stop), "cudaEventElapsedTime");
    check(cudaMemcpy(output.data(), device_values, bytes, cudaMemcpyDeviceToHost), "D2H");
    check(cudaEventDestroy(stop), "cudaEventDestroy(stop)");
    check(cudaEventDestroy(start), "cudaEventDestroy(start)");
    check(cudaFree(device_values), "cudaFree");

    for (int i = 0; i < size; ++i) {
        if (output[i] != input[i] + 1) {
            std::cerr << "CPU/GPU mismatch at index " << i << ": expected "
                      << input[i] + 1 << ", received " << output[i] << '\n';
            return EXIT_FAILURE;
        }
    }
    std::cout << "PASS: " << size << " CPU/GPU results match; kernel_ms=" << kernel_ms << '\n';
}
