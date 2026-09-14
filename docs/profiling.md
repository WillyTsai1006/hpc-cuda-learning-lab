# 效能分析

## 原則

不要只憑直覺最佳化，先測量。

## 三個計時層級

使用三個層級進行測量：

1. 整個應用程式的 wall-clock time。
2. 使用 CUDA event 測量 kernel 或 library call。
3. 使用 Nsight 分析 kernel 細節。

## 基本指標

Stencil：

- 經過時間
- 每秒更新的 cell 數
- 有效記憶體頻寬
- 實際 occupancy
- global memory 讀寫效率（load/store efficiency）

Sparse solve：

- matrix 尺寸
- nonzero 數量
- 殘差範數（residual norm）
- iterative method 的 iteration 次數
- 求解時間（solve time）

Multi-GPU：

- 總執行時間
- 運算時間
- halo exchange 時間
- speedup
- 平行效率（parallel efficiency）

## Nsight Systems

用它回答下列問題：

- kernel 是否與 memory copy 重疊執行？
- GPU 是否閒置？
- 同步是否太頻繁？

範例：

```bash
nsys profile -o stencil ./build/stencil --nx 4096 --ny 4096 --steps 100
```

## Nsight Compute

用它回答下列問題：

- kernel 是否受記憶體頻寬限制？
- memory access 是否 coalesced？
- shared memory 是否真的有幫助？

範例：

```bash
ncu ./build/stencil --nx 4096 --ny 4096 --steps 100
```
