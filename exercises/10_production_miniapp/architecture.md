# Mini-App Architecture

## 選用的 Solver

- 來源練習：
- 選擇原因：
- CPU fallback：

## Component Boundary

```text
CLI/config
    |
problem setup -> solver interface -> CPU or GPU backend
    |                                  |
correctness check                 timing/profiling
    |
checkpoint + benchmark output
```

在開始整合前，將每個 component 的輸入、輸出、ownership 與錯誤行為寫在這裡。
