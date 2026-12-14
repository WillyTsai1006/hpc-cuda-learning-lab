# Go Challenge × vLLM GPU Optimization Track

## 目標

這個 Track 共用既有 `hpc-cuda-learning-lab` 練習，**不建立第二套重複的 CUDA lab**。

1. Go Challenge：以競賽正式題目、規則、指定 GPU 和評分方式為準，建立正確性與效能量測能力。
2. TAIONE／vLLM：研究真實 LLM inference 瓶頸，提出有測試與 benchmark 的上游貢獻。
3. 以《Accelerated Computing with HIP》作為 GPU programming / performance engineering 參考教材。CUDA 與 HIP 觀念相通，但在 NVIDIA CUDA 上通過的實驗不代表在 AMD ROCm 上完成驗證。

## 來源

- [NTHU LSALAB: Accelerated Computing with HIP](https://github.com/NTHU-LSALAB/Accelerated-Computing-with-HIP)
- [vLLM](https://github.com/vllm-project/vllm)
- [TAIONE](https://taione.org/)
- [Go Challenge 官方競賽規則：待核對原始公告與正式簡章]（不得將假定規則當成確認資訊）

## 學習與驗收

| 階段 | 使用既有練習 | 核心能力 | 驗收 |
|---|---|---|---|
| P0 | 01 CUDA Stencil | Grid/Block/Thread、正確性、Boundary | 兩種以上尺寸與 CPU reference 比對 |
| P1 | 01 CUDA Stencil | Coalescing、Shared-memory tiling | 正確性一致；紀錄 global/tiled kernel 時間 |
| P2 | 05 CUDA Reduction | Parallel reduction、同步、CUB baseline | 邊界尺寸、浮點誤差、量測與 profiler 證據 |
| P3 | 06 Dense Linear Algebra | GEMM、資料布局、library baseline | CPU/GPU 對照、分拆 transfer/compute |
| P4 | 08 CUDA Stream Pipeline | Asynchrony、overlap、events | Nsight timeline 與重現命令 |
| P5 | vLLM 上游專案 | Benchmark、Issue、最小可驗證修改 | Reproducer、correctness、pre/post 性能數據、PR |

既有 Poisson／FFT／Multi-GPU／MPI／miniapp 保留在原 HPC 主線，不因競賽臆測而刪改。

## 每一輪實驗的流程

1. 先記錄問題尺寸、dtype、硬體、driver、compiler、CUDA 版本、量測範圍和正確性容許誤差。
2. 先完成 CPU/library baseline 與 correctness，再進行 kernel 最佳化。
3. 使用 warm-up 和多次執行，分別量測 host/device copy、kernel execution、end-to-end latency。
4. 假說必須有 profiling 數據，保留沒有效果或 regression 的結果。
5. 每次只做一項可歸因的修改；將結果寫入該練習 `notes.md`。

## 下一步：P0.1

打開 [01 CUDA Stencil](../exercises/01_cuda_stencil/README.md)：

- 閱讀題目中的 5-point heat stencil，確認 row-major index 如何對應 `x, y`。
- 在 `src/stencil_cpu.cpp` 完成 CPU reference（若仍是 TODO）。
- 在 `src/stencil_cuda.cu` 實作 Grid/Block/Thread 的 2D mapping 與固定邊界；先不要寫 shared-memory 版本。
- 以小型手算案例驗證，再跑不同輸入尺寸。
- 更新 `notes.md`，標示實測結果，不填造假的 benchmark。

## 待確認的競賽細節

正式賽制尚未經原始簡章核實：比賽日期、指定 AMD/NVIDIA GPU、作業環境、題目、禁止使用的函式庫、正確性容差、評分方式、提交格式與 AI 工具使用條款。取得官方資料後據實更新；在此之前不把 CUDA-only 結果當 HIP 比賽成果。
