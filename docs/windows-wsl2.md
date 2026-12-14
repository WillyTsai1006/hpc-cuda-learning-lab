# Windows 11 / WSL2 CUDA development

This repository supports two development workflows. **WSL2 Ubuntu 24.04 is the primary path** for HPC and future vLLM work. Native Windows 11 is a supported secondary path for the single-GPU CUDA exercises.

The existing exercises contain intentionally incomplete TODOs; a successful **build does not imply that a kernel is implemented or correct**.

## Path A: WSL2 Ubuntu (recommended)

From Windows PowerShell:

```powershell
wsl --list --verbose
wsl -d Ubuntu-24.04
```

From inside WSL2 Ubuntu:

```bash
nvidia-smi
command -v nvcc || true
nvcc --version
cmake --version
g++ --version
ninja --version
```

If `nvcc` is absent, install the **Linux CUDA Toolkit only**, following NVIDIA's current [CUDA on WSL guide](https://docs.nvidia.com/cuda/wsl-user-guide/). **Do not install an NVIDIA Linux GPU driver, `cuda-drivers`, or `nvidia-open` in WSL2**: the Windows driver provides GPU access. Do not choose a package that pulls in a Linux display driver.

Keep the working copy within WSL2's Linux filesystem (e.g. `~/projects`) rather than `/mnt/c/` or `/mnt/d/` for predictable filesystem performance:

```bash
mkdir -p ~/projects
cd ~/projects
git clone https://github.com/WillyTsai1006/hpc-cuda-learning-lab.git
cd hpc-cuda-learning-lab
bash scripts/check_scaffold.sh
cmake -S exercises/01_cuda_stencil -B build/wsl-stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/wsl-stencil
```

`120` targets the author's RTX 5060 Laptop GPU (Blackwell, compute capability 12.0). For a different GPU, query its compute capability and replace this value. Confirm your installed CUDA Toolkit supports that GPU architecture. There is no root `CMakeLists.txt`; always pass an exercise directory to `cmake -S`.

**Expected first-exercise result:** the executable may compile, but `run_cuda_heat_solver` currently throws `std::runtime_error` by design. Implement the exercise TODOs before using it as a correctness or performance baseline.

## Path B: native Windows 11 (MSVC + CUDA)

Use a **Developer PowerShell for VS 2022** (or an environment with MSVC initialized):

```powershell
git clone https://github.com/WillyTsai1006/hpc-cuda-learning-lab.git
cd hpc-cuda-learning-lab
./scripts/check_scaffold.ps1
where.exe cl
where.exe nvcc
nvcc --version
cmake --version
ninja --version
cmake -S exercises/01_cuda_stencil -B build/windows-stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/windows-stencil
```

If the environment's CUDA Toolkit does not support compute capability 12.0, install a compatible Toolkit; **the installed Windows NVIDIA driver version is not the same as the `nvcc` Toolkit version**. A separate CMake build directory per operating system is mandatory; never share a CMake cache between Windows and WSL2.

Not all later exercises are equally portable: NCCL and MPI are better tackled under WSL2 / Linux. Native-Windows success here is **not** a claim that every exercise builds or runs unchanged.

## Acceptance checklist

1. Record the OS, GPU, GPU driver, Toolkit/`nvcc`, CMake, C++ compiler, and Ninja versions.
2. `scripts/check_scaffold.*` passes (file presence only).
3. Exercise 01 compiles independently on the chosen platform.
4. Distinguish successful compilation from missing TODO implementation.
5. After implementing the exercise, validate output against the CPU reference and benchmark a Release build.

For the official WSL installation and limitations, consult [NVIDIA CUDA on WSL](https://docs.nvidia.com/cuda/wsl-user-guide/).
