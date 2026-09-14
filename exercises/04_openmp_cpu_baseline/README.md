# 練習 04：OpenMP CPU Baseline

## 題目

對大型陣列求和，先完成 serial baseline，再用 OpenMP 平行化。這個練習不追求複雜演算法，而是建立正確的 CPU scaling 實驗方法。

## 任務

1. 實作 serial sum 與計時。
2. 實作 OpenMP reduction，不使用 lock 或每次 iteration 的 atomic。
3. 驗證不同 thread 數的結果與 serial baseline 在容許誤差內一致。
4. 測量 1、2、4、8 threads 的 speedup 與 parallel efficiency。
5. 改變 input size，判斷何時受 memory bandwidth 限制。
6. 額外實驗：加入 `omp simd`，觀察 compiler optimization report。

## 驗收條件

- 能說明錯誤的 shared accumulator 為何產生 data race。
- 每個設定至少執行五次，回報 median。
- 不把 serial debug build 與 parallel release build 比較。
- 在 `notes.md` 記錄 CPU 型號、thread 數、input size 與結果。

## 建置

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/openmp_baseline
```
