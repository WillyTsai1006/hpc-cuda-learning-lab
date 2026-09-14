# 工具鏈

## 建議環境

使用 Linux 或 WSL2 Ubuntu，可以得到較順暢的 HPC 工作流程。

最低需求：

- NVIDIA driver
- CUDA Toolkit
- CMake
- 與 CUDA Toolkit 相容的 C++ compiler
- Nsight Systems
- Nsight Compute

專案 2 需要：

- cuSPARSE
- cuSOLVER

專案 3 需要：

- NCCL，用於單機 multi-GPU 通訊
- 後續再加入 MPI，最好使用 CUDA-aware MPI

其他練習需要：

- OpenMP：練習 04
- CUB：練習 05，通常隨 CUDA Toolkit 提供
- cuBLAS 與 cuSOLVER：練習 06
- cuFFT：練習 07
- MPI implementation 與 development headers：練習 09

## 驗證 CUDA 環境

```bash
nvidia-smi
nvcc --version
cmake --version
g++ --version
```

MPI 練習再確認：

```bash
mpicxx --version
mpirun --version
```

## 建置流程

每個練習最終都應該支援：

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/<program> --help
```

## 為何要使用 Release Build

使用 debug build 進行 HPC 計時通常會產生誤導。用 debug build 檢查正確性，用 Release build 進行 benchmark。

## 每次 Benchmark 都要記錄

- Git commit hash
- OS 與 kernel version
- CPU、GPU 與 GPU driver
- CUDA、compiler、CMake 與 library version
- 完整 build command 與 run command
- problem size、精度、iteration 與重複次數

## 版本注意事項

CUDA、driver 與 compiler 的相容性會隨時間改變。安裝前，請依照你的作業系統、driver 與 compiler 版本，查閱 NVIDIA CUDA Toolkit 官方文件。
