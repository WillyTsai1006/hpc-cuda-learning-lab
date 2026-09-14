# 練習 02：cuSPARSE + cuSOLVER Poisson Solver

## 題目

將 2D Poisson 方程離散化為 sparse linear system 並求解：

```text
A*x = b
```

在 regular grid 上使用 5-point Laplacian。

## 檔案

- `src/build_laplacian.cpp`：sparse matrix 建構鷹架。
- `src/poisson_solver.cu`：cuSPARSE/cuSOLVER 鷹架。
- `src/main.cpp`：主程式鷹架。
- `notes.md`：在這裡記錄 residual 與計時結果。

## 任務

1. 以 CSR 格式建立 2D Laplacian matrix。
   - 驗證：row pointer 長度為 `n + 1`。
   - 驗證：nonzero 數量符合 grid 尺寸所對應的合理範圍。

2. 實作 CPU residual 檢查。
   - 驗證：計算 `||b - A*x||`。

3. 使用 cuSPARSE 進行 sparse matrix-vector multiplication。
   - 驗證：GPU SpMV 與 CPU SpMV 結果一致。

4. 使用 cuSOLVER 或 iterative method 求解。
   - 驗證：residual norm 逐步下降。

5. 對多種 grid 尺寸進行 solve time benchmark。
   - 驗證：記錄 matrix 尺寸、nonzero 數量、residual 與時間。

## 限制

- 從正方形 grid 開始。
- 一開始只使用 CSR。
- 不要加入 finite element method。
- baseline solver 能運作之前，不要加入 preconditioner。

## 預期學會

- PDE 離散化
- sparse matrix 儲存方式
- CSR 索引
- 以 residual 判斷正確性
- 使用 GPU library 完成 HPC 工作
