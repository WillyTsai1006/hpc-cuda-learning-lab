# 練習 07：cuFFT Spectral Method

## 題目

先完成 real-to-complex 與 complex-to-real round trip，再於頻域實作簡單 low-pass filter。不要從頻譜圖是否「看起來合理」判斷正確性。

## 任務

1. 為很小的 signal 實作 O(N^2) DFT reference。
2. 使用 cuFFT 完成 R2C forward transform。
3. 執行 C2R inverse transform，加入正確 normalization。
4. 驗證 impulse、single-frequency sine 與混合頻率 signal。
5. 在頻域移除高頻成分，再驗證輸出。
6. 比較每次建立 plan 與重用 plan 的成本。

## 驗收條件

- round-trip error 在設定容許誤差內。
- 能解釋 R2C output size、Hermitian symmetry 與 normalization。
- benchmark 分開記錄 plan creation 與 execution time。
- 測試包含不是 2 次方的 signal length。
