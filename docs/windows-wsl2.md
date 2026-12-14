# Windows 11 / WSL2 CUDA development

WSL2 Ubuntu 24.04 is the primary environment for the HPC exercises and future vLLM work. Native Windows uses MSVC for the CUDA and CPU exercises. See the [environment report](environment-report.md) for installation steps, tool versions, and the acceptance matrix.

## WSL2 Ubuntu

From PowerShell, run `wsl -d Ubuntu-24.04`. Clone into the Linux filesystem for the main working copy.

```bash
mkdir -p ~/projects
cd ~/projects
git clone https://github.com/WillyTsai1006/hpc-cuda-learning-lab.git
cd hpc-cuda-learning-lab
export PATH="/usr/local/cuda-13.1/bin:$PATH"
bash scripts/check_scaffold.sh
cmake -S exercises/01_cuda_stencil -B build/wsl/01_cuda_stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/wsl/01_cuda_stencil
```

Use the Windows NVIDIA driver and install only the Linux CUDA Toolkit inside WSL. Follow the [NVIDIA CUDA on WSL guide](https://docs.nvidia.com/cuda/wsl-user-guide/).

## Native Windows 11

Run these commands from an x64 Developer PowerShell for Visual Studio 2022 in a Windows filesystem checkout.

```powershell
./scripts/check_scaffold.ps1
Get-Command cl,nvcc,cmake,ninja
cmake -S exercises/01_cuda_stencil -B build/windows/01_cuda_stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/windows/01_cuda_stencil
```

## Building other exercises

Use the same two commands with the corresponding exercise directory and its own build directory. Omit `-DCMAKE_CUDA_ARCHITECTURES=120` for CPU-only exercises 04 and 09. Architecture `120` targets the RTX 5060 Laptop GPU (compute capability 12.0). Check `nvcc --list-gpu-code` and use the architecture of your GPU. Keep the Windows and WSL CMake caches separate.

Each exercise resolves only its own dependencies. For example, exercise 09 requires an MPI implementation with development headers and libraries. Exercise 03 currently builds its scaffold with CUDA alone. NCCL is a dependency for future use of that exercise. Exercise 10 currently contains planning material.

For a runtime check of the development environment, build and run the independent smoke test in the [environment report](environment-report.md). Exercise 01 currently reaches the `run_cuda_heat_solver` TODO at runtime. Each exercise defines its own correctness checks for when its core implementation is ready.
