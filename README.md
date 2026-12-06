# Chaos-Module-ScreenCover

「遮盖熄屏」开关。入口出现在 Core 首页「更多 → 插件管理」以及「工具」页，与文件管理并列。

- 模块 ID：`screen_cover`
- 目标：`p67-3.101.043`（10 Pro）、`n67-3.1.190`（9 Pro）
- 页面：一页，一行 `CUBE_ROW_SWITCH`（关闭遮盖熄屏）
- 配置：`/data/chaos/disable-touch-palm.cfg`（一字节，1 = 关闭）
- 依赖宿主扩展：`cube_host_v1.get_touch_palm / set_touch_palm`

开关语义是「关闭遮盖熄屏」：开启时系统 `touch_palm=0`。宿主持久化并在启动时恢复一次。
固件没有经过验证的 palm 字段时返回不可用，模块显示「当前固件不支持」。
