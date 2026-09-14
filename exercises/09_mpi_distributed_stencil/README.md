# 練習 09：MPI Distributed Stencil

## 題目

將 2D stencil 沿 y 維度切分到多個 MPI ranks。第一版只使用 CPU buffer；正確後再選做 CUDA-aware MPI，避免一次同時除錯三個系統層級。

## 任務

1. 實作能處理不整除 row 數的 1D domain decomposition。
2. 使用 `MPI_Sendrecv` 完成 blocking halo exchange。
3. 與 single-process 結果比較。
4. 改用 `MPI_Irecv`/`MPI_Isend`，先算不依賴 halo 的 interior rows。
5. 使用 `MPI_Wtime` 分開測量 compute 與 communication。
6. 在 1、2、4 ranks 執行 strong scaling；資源允許時再做 multi-node。
7. 選做：確認 MPI implementation 支援後，改用 CUDA-aware MPI device buffer。

## 驗收條件

- 1、2、4 ranks 結果在容許誤差內一致。
- 能處理 global rows 無法被 rank 數整除。
- 不依賴剛好相同的 send/receive 順序避免 deadlock。
- 能說明 latency、bandwidth、message size 與 compute/communication ratio。

## 執行

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
mpirun -np 2 ./build/mpi_stencil
```
