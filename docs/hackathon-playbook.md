# Hackathon 實戰手冊

## 前 30 分鐘

1. 寫下輸入、輸出、資料規模與正確性判準。
2. 建立最小 CPU 或 library baseline。
3. 準備一個 1 秒內完成的小案例，以及一個能看出瓶頸的大案例。
4. 記錄硬體、compiler、CUDA 與 dependency 版本。

## 前 2 小時

1. 取得第一個正確結果，不做進階最佳化。
2. 將計時拆成 I/O、host/device transfer、compute 與 communication。
3. 執行至少一次 Nsight Systems，確認時間實際花在哪裡。
4. 只選一個最大瓶頸處理。

## 最後交付

- 一條可直接執行的 build command。
- 一條小型 correctness command。
- 一條正式 benchmark command。
- baseline 與最佳版本的比較表。
- 一段誠實結論：改善多少、在哪個硬體與問題尺寸成立、有哪些限制。

## 常見失敗

- 只展示最快數字，沒有 correctness evidence。
- 把第一次 CUDA call 的初始化成本混入 kernel benchmark。
- 忘記同步，導致計時只量到 launch latency。
- CPU 與 GPU 使用不同演算法、精度或終止條件。
- 一開始就加入 multi-GPU，讓 correctness 與 communication bug 混在一起。
- demo 只能在作者機器執行。
