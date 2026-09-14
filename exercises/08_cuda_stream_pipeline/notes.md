# 筆記：CUDA Streams Pipeline

## 硬體能力

- GPU：
- asyncEngineCount：
- Host memory 類型：

## Benchmark

| count | chunk_size | streams | transfer_ms | compute_ms | total_ms | 備註 |
|---:|---:|---:|---:|---:|---:|---|
| | | 1 | | | | sequential |
| | | 2 | | | | |
| | | 4 | | | | |

## Timeline 結論

指出哪些工作重疊、哪些工作仍序列化，以及證據位於 timeline 的哪個區段。
