# SysTraceMon — 定制增强版

基于 [SysTrace](https://github.com/Stars-22/SysTrace)（MIT）深度定制的 Windows 系统性能历史监控工具。**单文件 exe、免安装、低开销**，专门解决"偶发卡顿但任务管理器一切正常、事后无法归因"的问题。

原版 README 见 [README.md](README.md)。本文档只讲定制增强部分。

## 为什么做这个

Windows 任务管理器只能看实时，看不到历史。偶发卡顿（磁盘瞬时排队、某进程秒级爆发、驱动 DPC 飙升）事后根本查不到。这个工具把"记录"和"归因"闭环：

1. 7×24 静默记录 CPU / 内存 / GPU / 磁盘响应 / 网速 / DPC 等曲线
2. 卡顿发生时自动打点（磁盘响应 >20ms、DPC >10%、CPU >80%）
3. 点一个卡顿点 → 立刻看到当时哪个进程在涨、哪个指标是元凶、是哪块盘

## 相比原版的增强

- **新指标**：GPU 利用率、磁盘响应时间（按物理盘，如"磁盘 0 (C: D:)"）、DPC/中断时间
- **卡顿事件自动检测 + 飙升归因**：事件面板 + 点事件看四维增量 TOP（CPU/内存/IO读/IO写）+ 新出现进程
- **进程图标**：进程表显示真实 exe 图标，磁盘图标库持久化缓存
- **进程名池化**：内存从 205MB 降到 103MB（同 7200 快照 × 309 进程测试数据）
- **分层历史**：最近 2 小时 1 秒粒度在内存；7 天 10 秒粒度归档在磁盘（只存 TOP50 活跃进程，约 76MB）；查询走索引不进内存
- **历史分析弹窗**：页内弹窗，含分析结论、KPI、24 小时卡顿分布、元凶指标表、高频进程、卡顿明细
- **亮色主题 + 全中文界面**、CSV 导出、进程搜索、服务化（`--foreground` + 优雅停止）

## 快速开始

```bat
SysTraceMon.exe --foreground
```

浏览器打开 `http://127.0.0.1:26616`。

配置文件 `config.json`（可选）：

```json
{
  "port": 26616,
  "interval_ms": 1000,
  "heatmap_capacity": 86400,
  "snapshot_capacity": 7200,
  "archive_retention_days": 7,
  "archive_top_processes": 50,
  "data_dir": "./data",
  "persist": true,
  "foreground": true
}
```

命令行参数优先级高于配置文件。用 `--config config.json` 加载配置。

## 编译

需要 MinGW-w64（POSIX threads + UCRT）或 MSVC，C++20。

```bash
g++ -std=c++20 -O2 -static -o SysTraceMon.exe \
  main.cpp src/collector.cpp src/http_server.cpp src/json_serializer.cpp \
  src/persistence.cpp src/tray_icon.cpp src/icon_extractor.cpp \
  src/name_pool.cpp src/archive.cpp \
  -Isrc -Ithird_party/httplib \
  -lpsapi -lkernel32 -lws2_32 -lpdh -liphlpapi -lshell32 -lgdiplus -lole32
```

或用 CMake：

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

前端改动后需重新生成嵌入头文件：

```bash
python scripts/embed_index.py
```

## 数据说明

- 实时数据：`data/systrace_*.bin`（二进制追加日志，重启自动恢复）
- 长期归档：`data/systrace_archive.bin`（10 秒粒度，7 天，TOP50 进程）
- 图标库：`data/icons/`
- 所有数据**仅存本地**，不联网、不外传

注意：`data_dir` 必须是纯 ASCII 路径——MinGW 的 `fopen` 打不开中文路径。

## 内存与历史

| 层 | 粒度 | 时长 | 位置 | 占用 |
|---|---|---|---|---|
| 进程快照 | 1 秒 | 2 小时 | 内存 | 约 100MB |
| 长期归档 | 10 秒 | 7 天 | 磁盘 | 约 76MB |
| 指标曲线 | 1 秒 | 24 小时 | 内存 | 约 10MB |

想降低内存：把 `snapshot_capacity` 调小（3600=1小时约 60MB，1800=30分钟约 40MB）。

## 阈值

卡顿事件判定：磁盘响应 >20ms、DPC >10%、CPU >80%。可在 `src/collector.cpp` 的 `detect_spikes()` 调整。

## 许可

基于 SysTrace（MIT），保留原版权。定制部分遵循同一许可。
