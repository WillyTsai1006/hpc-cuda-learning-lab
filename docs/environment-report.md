# HPC/CUDA 環境驗收報告

驗收日期為 2026-12-15。主要工作目錄為 WSL2 Ubuntu 的 `/home/willy/projects/hpc-cuda-learning-lab`。PR [#2](https://github.com/WillyTsai1006/hpc-cuda-learning-lab/pull/2) 的 `c8b4317` 已快轉整合至本機 `main`，其 Windows 與 WSL2 指令已依照本次驗證修訂。

## 硬體與工具鏈

- 主機為 Windows 11 家用版 x64（build 26300.10251），Intel Core i5-13450HX（10 核心、16 執行緒），48 GB RAM。WSL2 可見 16 個邏輯 CPU、約 23 GiB RAM，另有 6 GiB swap。
- 一張 NVIDIA GeForce RTX 5060 Laptop GPU，8 GB VRAM（`nvidia-smi` 回報 8151 MiB）、Compute Capability 12.0。Windows NVIDIA 驅動為 591.91，`nvidia-smi` 的 CUDA 欄位為 13.1。
- WSL 3.0.5.0，Ubuntu 24.04.5 LTS，kernel `6.18.58.1-microsoft-standard-WSL2`。CUDA 驅動介面由 Windows 提供，WSL 使用 `/usr/lib/wsl/lib/libcuda.so.1`。

| 工具或元件 | WSL2 Ubuntu 24.04.5 | 原生 Windows 11 |
|---|---|---|
| CUDA Toolkit / nvcc | 13.1 Update 2 元件 / 13.1.115 | 13.1.0 / 13.1.80 |
| GCC / G++ | 13.3.0 | PATH 未找到 GCC/G++，使用 MSVC |
| MSVC | 使用 GCC/G++ | VS 2022 17.14.23，MSVC 19.44.35222 x64 |
| CMake | 3.28.3 | 4.4.4 |
| Ninja | 1.11.1 | 1.13.2 |
| Git | 2.43.0 | 2.50.1.windows.1 |
| GDB | 15.1 | PATH 未找到 GDB，原生工具鏈使用 Visual Studio 偵錯器 |
| OpenMP | 4.5（GCC `-fopenmp`，`libgomp1 14.2.0-4ubuntu2~24.04.2`） | 2.0（MSVC `/openmp`） |
| MPI | Open MPI 4.1.6（MPI API 3.1） | 缺少 MPI C++ 開發環境 |
| NCCL | 2.29.3（`2.29.3-1+cuda13.1`） | 使用 WSL2 |
| cuBLAS | 13.2.2.2 | 13.2.0.9 |
| cuSPARSE | 12.7.3.1 | 12.7.2.19 |
| cuSOLVER | 12.0.9.81 | 12.0.7.41 |
| cuFFT | 12.1.0.78 | 12.1.0.31 |
| CUB | 3.1.4 | 3.1.2 |
| Nsight Systems | 2025.5.2.266 | 2025.5.2.266 |
| Nsight Compute | 2025.4.1.0 | 2025.4.0.0 |
| Compute Sanitizer | 2025.4.1.0 | 2025.4.0.0 |

WSL2 與原生 Windows 均以獨立探測程式載入 cuBLAS、cuSPARSE、cuSOLVER 與 cuFFT 並讀取版本，並確認 CUB 標頭可編譯。WSL2 補裝實際載入 cuSPARSE 所需的 `libnvjitlink-13-1 13.1.115-1` 後，探測程式通過。NCCL 在 WSL2 成功初始化並釋放單 rank communicator。

## WSL2 安裝與設定

本機已有 WSL2、GPU 驅動、GCC/G++、CMake、Git 和 GDB，因此沿用。新增 NVIDIA Ubuntu 24.04 APT 金鑰與套件庫，安裝所需的 CUDA 13.1 元件、Ninja、Open MPI 和 NCCL。安裝前檢查 APT 模擬結果，WSL2 禁止安裝 NVIDIA Linux GPU Driver。NCCL 固定使用與 Toolkit 對應的 `+cuda13.1` 套件。Windows 沿用既有 MSVC 和 NVIDIA 工具。

在 Ubuntu 24.04 內執行。若已設定 NVIDIA 套件庫，從 `sudo apt-get update` 開始。

```bash
cd /tmp
curl -fLO https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2404/x86_64/cuda-keyring_1.1-1_all.deb
sudo dpkg -i cuda-keyring_1.1-1_all.deb
sudo apt-get update
sudo apt-get install --no-install-recommends \
  cuda-nvcc-13-1 cuda-cccl-13-1 cuda-cuobjdump-13-1 cuda-cupti-13-1 \
  cuda-sanitizer-13-1 cuda-nsight-systems-13-1 cuda-nsight-compute-13-1 \
  libcublas-dev-13-1 libcusparse-dev-13-1 libcusolver-dev-13-1 libcufft-dev-13-1 \
  libnvjitlink-13-1 ninja-build openmpi-bin libopenmpi-dev \
  libnccl2=2.29.3-1+cuda13.1 libnccl-dev=2.29.3-1+cuda13.1
sudo ldconfig
export PATH="/usr/local/cuda-13.1/bin:$PATH"
nvcc --version
nvcc --list-gpu-code | grep -x sm_120
```

使用上方套件名稱在 Ubuntu 24.04 重建環境，套件庫可能更新相依元件的修補版本。CUDA 版本與 WSL GPU 支援請查閱 [NVIDIA CUDA on WSL User Guide](https://docs.nvidia.com/cuda/wsl-user-guide/) 及 [CUDA 13.1 Release Notes](https://docs.nvidia.com/cuda/archive/13.1.2/cuda-toolkit-release-notes/index.html)。

## Build Commands

在 Windows 與 WSL2 各自的 checkout 根目錄執行。每個練習各有 CMake 入口與建置目錄。缺少 MPI 時，仍可設定與建置其他練習。練習 04、09 為 CPU-only，省略 `CMAKE_CUDA_ARCHITECTURES`。使用其他 GPU 時，將 `120` 換成該裝置的架構。

```bash
cd ~/projects/hpc-cuda-learning-lab
export PATH="/usr/local/cuda-13.1/bin:$PATH"
bash scripts/check_scaffold.sh
cmake -S tools/cuda-smoke -B build/wsl/cuda-smoke -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/wsl/cuda-smoke
ctest --test-dir build/wsl/cuda-smoke -V

cmake -S exercises/01_cuda_stencil -B build/wsl/01_cuda_stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/wsl/01_cuda_stencil
```

原生 Windows 使用 VS 2022 x64 Developer PowerShell。

```powershell
./scripts/check_scaffold.ps1
cmake -S tools/cuda-smoke -B build/windows/cuda-smoke -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/windows/cuda-smoke
ctest --test-dir build/windows/cuda-smoke -V

cmake -S exercises/01_cuda_stencil -B build/windows/01_cuda_stencil -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CUDA_ARCHITECTURES=120
cmake --build build/windows/01_cuda_stencil
```

## GPU Smoke Test 與 profiler 指令

`tools/cuda-smoke` 使用獨立的小型整數測試。程式列舉裝置，選擇 device 0，配置 device memory，執行 H2D、kernel launch、CUDA event 計時和 D2H，並逐項比對 256 個 CPU/GPU 結果。CUDA 呼叫失敗或結果不一致時回傳非零結束碼。回報的 event 時間是單次環境驗證值。

```bash
smoke=build/wsl/cuda-smoke/cuda_smoke
cuobjdump --list-elf "$smoke"
compute-sanitizer --tool memcheck --error-exitcode 1 "$smoke"
nsys profile --trace=cuda --sample=none --cpuctxsw=none -o build/wsl/cuda-smoke/smoke "$smoke"
nsys stats --report cuda_gpu_kern_sum,cuda_gpu_mem_time_sum build/wsl/cuda-smoke/smoke.nsys-rep
ncu --section LaunchStats "$smoke"
```

```powershell
$smoke = 'build/windows/cuda-smoke/cuda_smoke.exe'
$nsys = 'C:\Program Files\NVIDIA Corporation\Nsight Systems 2025.5.2\target-windows-x64\nsys.exe'
cuobjdump --list-elf $smoke
compute-sanitizer --tool memcheck --error-exitcode 1 $smoke
& $nsys profile --trace=cuda --sample=none --cpuctxsw=none -o build/windows/cuda-smoke/smoke $smoke
& $nsys stats --report cuda_gpu_kern_sum,cuda_gpu_mem_time_sum build/windows/cuda-smoke/smoke.nsys-rep
ncu --section LaunchStats $smoke
```

### WSL2 實測

- `cuobjdump` 確認包含 `sm_120.cubin`。CTest **1/1 PASS**，列舉一張 RTX 5060 Laptop GPU（12.0），**256/256** 結果相符，CUDA event 記錄 **0.243648 ms**。
- Compute Sanitizer memcheck **PASS**，回報 `0 errors`。
- Nsight Systems CUDA trace **PASS**。`build/wsl/cuda-smoke/smoke.nsys-rep` 包含 1 次 `increment(int*)` kernel、1 次 H2D、1 次 D2H。
- Nsight Compute **BLOCKED**。`ncu` 成功連線到測試程式，擷取時回報 `ERR_NVGPUCTRPERM`。以 WSL root 重測仍收到相同錯誤，GPU 效能計數器權限由 Windows 主機管理。[NVIDIA Nsight Compute Profiling Guide](https://docs.nvidia.com/nsight-compute/ProfilingGuide/index.html)

### 原生 Windows 實測

- `cuobjdump` 確認包含 `sm_120.cubin`。CTest **1/1 PASS**，列舉一張 RTX 5060 Laptop GPU（12.0），**256/256** 結果相符，CUDA event 記錄 **0.050912 ms**。
- Compute Sanitizer memcheck **PASS**，回報 `0 errors`。
- Nsight Systems CUDA trace **PASS**，報告包含 1 次 `increment(int*)` kernel、1 次 H2D、1 次 D2H。
- Nsight Compute **FAIL**。`ncu --version` 可執行，實際擷取 `LaunchStats` 時 `ncu.exe` 以 `0xC0000409` 結束。Windows Application 事件記錄的錯誤模組為 `ucrtbase.dll`，尚未取得 metrics。

## 各練習驗收

`PASS` 表示編譯與連結成功，`FAIL` 表示發現建置問題，`BLOCKED` 表示硬體或依賴不足，`TODO` 表示教材的核心步驟待實作。以 Release 建置後直接啟動各程式，練習 09 使用 `mpirun -n 2`。各練習的數值正確性皆為 **TODO**。獨立 smoke test 的逐項比對結果另見上節。

| 練習 | WSL2 建置 | 原生 Windows 建置 | 執行狀態與首個可觀察結果 |
|---|---|---|---|
| 01 CUDA Stencil | PASS | PASS | TODO — `run_cuda_heat_solver` |
| 02 Sparse Poisson | PASS | PASS | TODO — `build_2d_laplacian` |
| 03 Multi-GPU Benchmark | PASS | PASS | TODO — `run_single_gpu_baseline`。實際 Multi-GPU 效能 **BLOCKED** |
| 04 OpenMP CPU Baseline | PASS | PASS | TODO — `run_serial_sum` |
| 05 CUDA Reduction | PASS | PASS | TODO — `reduce_cpu` |
| 06 Dense Linear Algebra | PASS | PASS | TODO — `gemm_cpu` |
| 07 cuFFT Spectral | PASS | PASS | TODO — `cufft_round_trip` |
| 08 CUDA Streams Pipeline | PASS | PASS | TODO — `run_sequential_pipeline` |
| 09 MPI Distributed Stencil | PASS | BLOCKED | WSL2 的兩個 MPI rank 均啟動，均在 `create_domain_slice` TODO 回傳 2。Windows 缺少 MPI C++ 開發環境 |
| 10 Production Mini-App | TODO | TODO | 目前有架構與規劃文件，尚無 CMake 專案或可執行檔 |

WSL2 練習 01–09 與原生 Windows 練習 01–08 均在表列 TODO 回傳 2。Windows PowerShell 5.1 的鷹架檢查已改用 UTF-8 BOM。Windows MSVC 與 NVCC 使用共用的 UTF-8 編譯選項以正確讀取中文原始檔。WSL 與 Windows 的鷹架檢查皆通過。

WSL2 實測紀錄位於 `build/wsl/task0-verification.log`，函式庫驗證紀錄位於 `build/wsl/task0-library-audit.log`。

## 已知限制

- 單機僅有一張 GPU，Multi-GPU halo exchange、peer access、strong scaling 與 weak scaling 的硬體驗證均 **BLOCKED**。
- Ubuntu 的 Open MPI 可執行 CPU buffer 流程，`ompi_info` 回報 `mpi_built_with_cuda_support=false`。跨主機 MPI 和 CUDA-aware MPI 尚未驗證。原生 Windows 的 MPI 依賴保留為次要環境的選用項目。
- 現有練習的 solver、kernel、通訊實作與數值驗收仍依各教材的 TODO 進行。環境 smoke test 的時間僅反映這次小型測試。
- 原生 Windows 的 Nsight Compute 擷取仍需排查。WSL2 GPU performance counters 的權限由 Windows 主機管理。[NVIDIA Nsight Compute Profiling Guide](https://docs.nvidia.com/nsight-compute/ProfilingGuide/index.html)

## 後續學習啟動指令

從 PowerShell 進入主要工作目錄。

```powershell
wsl -d Ubuntu-24.04 --cd /home/willy/projects/hpc-cuda-learning-lab
```

進入 WSL2 後，可先重跑 smoke test，再依[學習路線圖](learning-roadmap.md)建置練習 04。

```bash
export PATH="/usr/local/cuda-13.1/bin:$PATH"
ctest --test-dir build/wsl/cuda-smoke --output-on-failure
cmake -S exercises/04_openmp_cpu_baseline -B build/wsl/04_openmp_cpu_baseline -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/wsl/04_openmp_cpu_baseline
```
