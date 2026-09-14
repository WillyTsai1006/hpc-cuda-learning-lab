# 練習 01：CUDA Stencil Solver

## 題目

分別使用 CPU 與 GPU 實作 2D 熱方程 solver。

先使用以下規則更新內部格點：

```text
next[y,x] = current[y,x] + alpha * (
    current[y-1,x] + current[y+1,x] +
    current[y,x-1] + current[y,x+1] -
    4 * current[y,x]
)
```

邊界格點維持固定值。

## 檔案

- `src/stencil_cpu.cpp`：CPU 參考實作。
- `src/stencil_cuda.cu`：CUDA 實作鷹架。
- `src/main.cpp`：命令列主程式鷹架。
- `notes.md`：在這裡記錄 benchmark 觀察結果。

## 任務

1. 實作 CPU 單一步驟更新。
   - 驗證：使用小型 grid，確認結果可以手算檢查。

2. 實作使用 global memory 的 CUDA kernel。
   - 驗證：GPU 與 CPU 結果在容許誤差內一致。

3. 加入 CUDA event 計時。
   - 驗證：回報每一步所需的毫秒數。

4. 加入 shared-memory tiled kernel。
   - 驗證：與 global-memory kernel 比較。

5. 使用 Nsight Compute 分析效能。
   - 驗證：寫下 kernel 是否受記憶體頻寬限制。

## 限制

- 熱方程正確前，不要實作波動方程。
- 不要加入視覺化。
- 不要加入 template 或通用 N 維程式碼。

## 建議 CLI

```bash
./build/stencil --nx 1024 --ny 1024 --steps 100 --alpha 0.1
```

## 預期學會

- 2D CUDA 索引
- 邊界處理
- 使用 CPU 參考實作進行測試
- 記憶體頻寬限制
- shared memory 的取捨
