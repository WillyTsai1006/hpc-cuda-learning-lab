# 練習 06：Dense Linear Algebra

## 題目

使用 cuBLAS 計算 dense matrix multiplication，再使用 cuSOLVER 解小型 dense linear system。重點是正確處理資料 layout、library handle、workspace 與錯誤狀態。

## 任務

1. 明確選擇並記錄 host matrix layout。
2. 實作小尺寸 CPU GEMM，作為 correctness oracle。
3. 呼叫 cuBLAS GEMM，比較 2x2、非正方形與大型 matrix。
4. 使用 cuSOLVER LU factorization 解 `A*x=b`。
5. 計算 `||b-A*x||`，並檢查 solver 回傳的 `info`。
6. 分開測量 data transfer、GEMM、factorization 與 solve time。

## 驗收條件

- 測試不能只用 identity 或 symmetric matrix，避免 layout 錯誤被掩蓋。
- 能解釋 leading dimension 與 transpose flag。
- 能說明為何小 matrix 可能 CPU 比 GPU 快。
- 不手寫 CUDA GEMM 取代 cuBLAS；本題目在學 library integration。
