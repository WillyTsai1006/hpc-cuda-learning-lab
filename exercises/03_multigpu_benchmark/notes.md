# 筆記：Multi-GPU Benchmark

## 正確性

- Single-GPU baseline grid：
- Multi-GPU grid：
- 容許誤差：
- 結果：

## 強擴展（Strong Scaling）

| global_nx | global_ny | GPU 數量 | compute_ms | comm_ms | total_ms | speedup | efficiency |
|---:|---:|---:|---:|---:|---:|---:|---:|
| | | 1 | | | | 1.0 | 1.0 |
| | | 2 | | | | | |

## 弱擴展（Weak Scaling）

| local_nx | local_ny | GPU 數量 | cell 總數 | compute_ms | comm_ms | total_ms |
|---:|---:|---:|---:|---:|---:|---:|
| | | 1 | | | | |
| | | 2 | | | | |

## 效能分析結論

說明 scaling 損失發生在哪裡：kernel time、halo exchange、同步、PCIe/NVLink 或 launch overhead。
