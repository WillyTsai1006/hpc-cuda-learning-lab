# 練習 05：CUDA Reduction

## 題目

計算大型浮點陣列總和。依序比較 CPU、簡單 GPU、shared-memory reduction 與 CUB `DeviceReduce`。

## 任務

1. 建立 CPU 參考結果，測試全 1、隨機值、非 2 次方長度與空陣列。
2. 實作每個 block 輸出 partial sum 的 CUDA kernel。
3. 完成多階段 reduction，避免把大量 partial results 複製回 CPU 求和。
4. 以 CUDA event 計時，分開記錄 allocation、transfer 與 kernel time。
5. 使用 CUB `DeviceReduce` 建立 library baseline。
6. 用 Compute Sanitizer 檢查 memory 與 synchronization 問題。

## 驗收條件

- 能解釋浮點加法不具結合律，以及為何 GPU 結果不一定 bitwise identical。
- 能處理不是 block size 倍數的 input。
- 能說明 handwritten kernel 與 CUB 在維護成本和效能上的取捨。
- `notes.md` 中至少比較三種 input size 與兩種 block size。
