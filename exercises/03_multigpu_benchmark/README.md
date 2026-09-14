# 練習 03：Multi-GPU Benchmark

## 題目

將 2D grid 分割成多個 subdomain，把 stencil 延伸到多張 GPU。每張 GPU 更新自己的 subdomain，並與相鄰 GPU 交換 halo cells。

先完成單機 multi-GPU，確認正確後再加入 MPI。

## 檔案

- `src/single_gpu_baseline.cu`：baseline 鷹架。
- `src/multigpu_halo.cu`：multi-GPU 鷹架。
- `src/main.cpp`：benchmark 主程式鷹架。
- `notes.md`：在這裡記錄 scaling 結果。

## 任務

1. 重用或重寫一個乾淨的 single-GPU stencil baseline。
   - 驗證：結果與練習 01 相同。

2. 將 domain 分配到兩張 GPU。
   - 驗證：每張 GPU 負責一段連續區域。

3. 實作 halo exchange。
   - 驗證：multi-GPU 與 single-GPU 結果一致。

4. 分別測量運算時間與通訊時間。
   - 驗證：輸出兩項時間。

5. 執行 strong scaling 與 weak scaling benchmark。
   - 驗證：記錄 speedup 與 parallel efficiency。

## 限制

- 先沿 y 維度進行 1D decomposition。
- 從兩張 GPU 開始。
- peer-to-peer 或明確的 device copy halo exchange 能運作之前，不要加入 MPI。
- point-to-point halo exchange 正確之前，不要加入 NCCL collective operations。

## 預期學會

- 區域分解（domain decomposition）
- 邊界格點（halo cells）
- GPU 點對點複製（peer copy）
- 同步成本
- scaling 限制
- 更快的 kernel 與更快的完整應用程式之間的差異
