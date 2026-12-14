# HPC CUDA 學習實驗室

這個專案是一套引導式鷹架，讓你親手實作一系列小型 HPC 專案。它涵蓋 CPU 平行化、GPU kernel、數值函式庫、非同步執行、多 GPU、MPI 與可交付的 mini-app。

這不是完成版答案庫。核心演算法、CUDA kernel 與 solver 都保留給你實作；repository 提供問題定義、介面、TODO、驗收條件與實驗紀錄模板。

## 能力目標

- 在 hackathon 時快速建立正確 baseline、找到瓶頸並提出可量化改進。
- 在企業情境中交付可建置、可測試、可重現且能說明效能的 HPC 程式。
- 能判斷該自己寫 kernel，還是使用 cuBLAS、cuSPARSE、cuSOLVER、cuFFT、CUB、NCCL 或 MPI。

## 前提假設

- 主要環境：在 Linux 或 WSL2 上進行 NVIDIA GPU 開發。
- 語言：C++17 與 CUDA C++。
- 建置工具：CMake。
- 效能分析工具：Nsight Systems 與 Nsight Compute。
- 專案 3 的叢集層：先完成單機多 GPU，再加入 MPI。

原生 Windows 可使用 MSVC 建置 CUDA 練習。MPI 與 NCCL 的主要開發環境為 Linux/WSL2。

## 學習順序

先閱讀：

1. [工具鏈](docs/toolchain.md)
2. [學習路線圖](docs/learning-roadmap.md)
3. [效能分析](docs/profiling.md)
4. [能力地圖](docs/capability-map.md)
5. [Hackathon 實戰手冊](docs/hackathon-playbook.md)

接著依序實作：

1. [練習 01：CUDA Stencil](exercises/01_cuda_stencil)
2. [練習 02：Sparse Poisson](exercises/02_poisson_sparse)
3. [練習 03：Multi-GPU Benchmark](exercises/03_multigpu_benchmark)
4. [練習 04：OpenMP CPU Baseline](exercises/04_openmp_cpu_baseline)
5. [練習 05：CUDA Reduction](exercises/05_cuda_reduction)
6. [練習 06：Dense Linear Algebra](exercises/06_dense_linear_algebra)
7. [練習 07：cuFFT Spectral Method](exercises/07_cufft_spectral)
8. [練習 08：CUDA Streams Pipeline](exercises/08_cuda_stream_pipeline)
9. [練習 09：MPI Distributed Stencil](exercises/09_mpi_distributed_stencil)
10. [練習 10：Production Mini-App](exercises/10_production_miniapp)

## 完成定義

每個專案都有自己的檢查清單。只有符合下列條件才算完成：

- 已使用 CPU 參考實作或數學不變量驗證正確性。
- 已用可重現的命令列參數測量效能。
- 已在該練習的 `notes.md` 寫下簡短結果。
- 能具體說明瓶頸屬於運算、記憶體頻寬、同步、PCIe/NVLink 或網路通訊。
- 能讓另一個人在乾淨環境依照 README 重現結果。

## 專案結構

```text
docs/
  learning-roadmap.md
  math-background.md
  profiling.md
  toolchain.md
exercises/
  01_cuda_stencil/
  02_poisson_sparse/
  03_multigpu_benchmark/
  04_openmp_cpu_baseline/
  05_cuda_reduction/
  06_dense_linear_algebra/
  07_cufft_spectral/
  08_cuda_stream_pipeline/
  09_mpi_distributed_stencil/
  10_production_miniapp/
scripts/
  check_scaffold.ps1
  check_scaffold.sh
```

## 環境設定與驗收

請參閱 [WSL2 與 Windows 建置流程](docs/windows-wsl2.md) 和 [環境驗收報告](docs/environment-report.md)。

## 第一個命令

在 PowerShell 中執行：

```powershell
./scripts/check_scaffold.ps1
```

在 Fedora/Linux 中執行：

```bash
./scripts/check_scaffold.sh
```

這只會確認鷹架檔案是否存在，不會編譯 CUDA 程式。
