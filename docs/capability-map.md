# HPC 能力地圖

| 能力範疇 | 對應練習 | 你要能回答的問題 | 可展示證據 |
|---|---|---|---|
| CPU 平行化 | 04 | data race 在哪裡？為何 thread 增加後不再加速？ | scaling 表、OpenMP 實作、分析結論 |
| GPU kernel | 01、05 | 存取是否 coalesced？同步是否必要？ | CPU/GPU correctness、Nsight Compute 指標 |
| Sparse solver | 02 | CSR 如何表示？殘差是否足夠小？ | matrix 檢查、residual、solver benchmark |
| Dense linear algebra | 06 | 資料 layout 與 leading dimension 是否正確？ | GEMM/solve 驗證、cuBLAS benchmark |
| FFT | 07 | normalization 放在哪裡？頻域結果如何驗證？ | round-trip error、頻譜測試 |
| 非同步執行 | 08 | copy 與 compute 真的重疊了嗎？ | Nsight Systems timeline、pipeline speedup |
| 單機多 GPU | 03 | halo exchange 是否正確？通訊佔比多少？ | strong/weak scaling、correctness comparison |
| 分散式運算 | 09 | 如何避免 deadlock？如何切分不整除資料？ | 1/2/4 ranks 結果、MPI timing |
| 工程交付 | 10 | 別人能否重現？失敗時能否定位？ | README、CTest、benchmark artifact、checkpoint |

## Hackathon 能力

- 30 分鐘內建立可驗證 baseline。
- 先測量再選擇最佳化方向。
- 在硬體、資料與時間受限時縮小問題，但保留正確性檢查。
- 用一張表與一張 profiler 圖說清楚改進是否有效。

## 企業實戰能力

- 清楚定義輸入、輸出、錯誤與數值容許誤差。
- 區分 kernel、傳輸、通訊與整體應用時間。
- 固定版本、建置命令、硬體資訊與 benchmark 參數。
- 對無 GPU、GPU 數量不足、MPI rank 配置錯誤等情況給出可理解訊息。
- 不誇大 scaling 或效能結論，保留限制與失敗實驗。
