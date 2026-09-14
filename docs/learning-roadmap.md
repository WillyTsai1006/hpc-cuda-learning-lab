# 學習路線圖

## 原則

每個模組都依照同一個循環完成：

```text
理解問題 -> CPU 或簡單 baseline -> 正確性驗證 -> benchmark -> profiler 證據 -> 一項最佳化 -> 結論
```

不要同時展開十個練習。完成一個模組的 `notes.md`，再進入下一個模組。

## 第一階段：平行運算基礎

### 練習 04：OpenMP CPU Baseline

學習 thread、data race、reduction、scheduling、SIMD 與 memory bandwidth。這是日後判斷 GPU speedup 是否可信的 CPU 對照組。

完成標準：serial 與 OpenMP 結果一致，能回報 speedup、parallel efficiency，並解釋 scaling 停滯原因。

### 練習 01：CUDA Stencil Solver

學習 grid/block/thread 索引、coalesced access、shared memory、邊界條件與 bandwidth-bound kernel。

完成標準：CPU/GPU 結果一致，測試至少三種 grid 尺寸，並以 profiler 證據說明瓶頸。

### 練習 05：CUDA Reduction

學習 reduction tree、warp primitive、同步、atomic operation，以及手寫 kernel 與 CUB 的取捨。

完成標準：不同輸入尺寸都正確，結果具有合理浮點誤差，並能解釋各版本效能差異。

## 第二階段：數值函式庫與演算法

### 練習 02：Sparse Poisson Solver

學習 PDE 離散化、CSR、SpMV、residual norm，以及 cuSPARSE/cuSOLVER 的角色。

完成標準：能建立 Laplacian matrix、驗證 SpMV，並回報求解殘差與時間。

### 練習 06：Dense Linear Algebra

學習 column-major layout、leading dimension、GEMM、LU solve，以及 cuBLAS/cuSOLVER 的錯誤檢查。

完成標準：CPU/GPU 結果一致，能區分資料傳輸時間與 library execution time。

### 練習 07：cuFFT Spectral Method

學習 FFT plan、複數資料、normalization、頻域濾波與 round-trip correctness。

完成標準：forward/inverse transform 能重建輸入，且與 CPU 小型參考結果一致。

## 第三階段：系統與通訊

### 練習 08：CUDA Streams Pipeline

學習 pinned memory、asynchronous copy、stream、event 與 copy/compute overlap。

完成標準：先得到 sequential baseline，再以 timeline 證明真正重疊，不能只依賴 wall-clock time 推測。

### 練習 03：Multi-GPU Benchmark

學習單機 domain decomposition、peer access、halo exchange、strong scaling 與 weak scaling。

完成標準：single-GPU 與 multi-GPU 結果一致，並分開記錄 compute 與 communication time。

### 練習 09：MPI Distributed Stencil

先用 CPU buffer 完成 nonblocking halo exchange，再視環境加入 CUDA-aware MPI。不要一開始同時除錯 CUDA、MPI 與網路。

完成標準：1、2、4 ranks 結果一致，沒有 deadlock，並能說明 communication/computation ratio。

## 第四階段：企業級整合

### 練習 10：Production Mini-App

選一個已完成 solver，加入命令列介面、輸入驗證、自動測試、CSV/JSON benchmark、checkpoint/restart、錯誤處理與可重現文件。

完成標準：另一個人能在乾淨 Fedora 環境建置、執行、驗證並重現至少一張效能表。

## 建議節奏

每個基礎模組約 1 至 2 週；MPI 與 capstone 各約 2 至 4 週。時間不是評分標準，驗證證據才是。

## 不該做的事

- 正確性尚未確認前，不要最佳化。
- 使用函式庫前，必須能說明它解決什麼問題。
- 不要隱藏 benchmark 參數、硬體資訊或失敗結果。
- 不要拿 CPU debug build 與 GPU release build 比較。
- 不要相信只執行一次的計時結果。
- 不要把 profiler 截圖當結論；先寫出你從數據得到的判斷。
