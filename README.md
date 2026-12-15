# Chaos-Module-ScreenCover

「遮盖熄屏」开关。入口出现在 Core 首页「更多 → 插件管理」以及「工具」页，与文件管理并列。

- 模块 ID：`screen_cover`
- 目标：`p67-3.101.043`、`p67-4.103.053`（10 Pro）、`n67-3.1.190`（9 Pro）
- 页面：一页，一行 `CUBE_ROW_SWITCH`（关闭遮盖熄屏）
- 配置：`/data/chaos/disable-touch-palm.cfg`（一字节，1 = 关闭）
- 依赖宿主扩展：`cube_host_v1.get_touch_palm / set_touch_palm`

开关语义是「关闭遮盖熄屏」：开启时系统 `touch_palm=0`。宿主持久化并在启动时恢复一次。
固件调用及持久化由 Core 的目标适配层负责。P67 使用其已核验的 RAM 设置和刷新接口；
N67 使用原生 palm 配置接口及 `persist.screen.touch_palm`，保持双击/滑动亮屏偏好，
不再把双击亮屏有效态误当作 palm。修复需要更新 Core，业务包 SDK 接口不变。

N67 精确 AP 回归覆盖配置/有效态、原生属性键、反复策略刷新及会话覆盖；
真实手环的熄屏触摸唤醒、充电和长期运行仍须验收。
