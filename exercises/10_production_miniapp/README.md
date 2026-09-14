# 練習 10：Production Mini-App

## 題目

從已完成的 stencil、Poisson 或 spectral solver 選一個，整理成別人可以建置、驗證、benchmark 與恢復執行的 mini-app。這題不新增數值演算法，重點是工程交付。

## 必要功能

1. 命令列參數：problem size、iterations、device、output path。
2. 輸入驗證：無效數值要回傳非零 exit code 與可理解訊息。
3. Correctness mode：小案例會與 CPU reference 或 analytical solution 比較。
4. Benchmark mode：輸出 machine-readable CSV 或 JSON。
5. Checkpoint/restart：中斷後能從固定 iteration 繼續。
6. CTest：至少涵蓋正常小案例、invalid input 與 checkpoint round trip。
7. 診斷：所有 CUDA/library call 都有錯誤檢查。
8. 文件：乾淨 Fedora 環境的 dependency、build、run 與 benchmark command。

## 限制

- 不建立 GUI。
- 不加入 database、web server 或分散式 scheduler。
- 不複製前面 solver；以 library target 或明確 source reuse 整合。
- 沒有實測的功能與效能不能寫成已支援。

## 驗收情境

```text
乾淨建置 -> 執行小型 correctness case -> 執行 benchmark
-> 產生 checkpoint -> 從 checkpoint 恢復 -> 比較最終結果
```

另一個人只看 README，應能在 15 分鐘內完成上述流程。若缺少 GPU，也應能建置或執行 CPU correctness path。

## Portfolio 交付物

- 一張 architecture 圖。
- 一張 baseline/optimized benchmark 表。
- 一張 profiler timeline 或 kernel report。
- 一段限制說明，不隱藏硬體、版本、problem size 或失敗結果。
