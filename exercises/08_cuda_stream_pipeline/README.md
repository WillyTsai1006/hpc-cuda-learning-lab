# 練習 08：CUDA Streams Pipeline

## 題目

處理大於單次工作集的連續資料。先建立 blocking transfer baseline，再把輸入切成 chunks，使用 pinned host memory 與多個 CUDA streams 重疊 H2D、kernel、D2H。

## 任務

1. 完成 sequential H2D -> kernel -> D2H 版本。
2. 用 CUDA event 與 wall-clock 分別測量。
3. 改用 pinned host memory，單獨測量它的影響。
4. 將資料切成 chunks，使用 2 至 4 個 non-default streams。
5. 使用 Nsight Systems timeline 確認 overlap，而不是只看總時間。
6. 比較不同 chunk size，說明太大或太小的代價。

## 驗收條件

- sequential 與 streamed output 一致。
- 能解釋為何 pageable memory 可能讓 async copy 退化。
- timeline 中能指出 copy engine、kernel 與 synchronization。
- 如果硬體無法 concurrent copy/compute，應記錄限制，不捏造 speedup。
