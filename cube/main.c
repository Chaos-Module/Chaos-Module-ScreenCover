/* SPDX-License-Identifier: Apache-2.0 */
/* 遮盖熄屏：一个开关，切换系统的触摸防误触（touch_palm）。
 * 固件访问、持久化和目标差异都由 Core 的 host 扩展处理；本模块只渲染
 * 一行 CUBE_ROW_SWITCH 并把点击转成 set_touch_palm。
 */
#include "cube_plugin.h"

enum { TOGGLE = 1 };

static const cube_host_v1 *host;
static int32_t disabled;
static int32_t unavailable;

static int32_t activate(const cube_host_v1 *api) {
  if (!api || api->size < offsetof(cube_host_v1, register_resource_sampler) ||
      api->abi != CUBE_ABI_V1)
    return -1;
  host = api;
  disabled = 0;
  unavailable = 0;
  return 0;
}

static int32_t deactivate(void) {
  host = NULL;
  return 0;
}

static const char *title(uint32_t page) {
  (void)page;
  return "遮盖熄屏";
}

static int32_t render(uint32_t page, const cube_ui_v1 *ui) {
  if (!host || !ui || ui->abi != CUBE_ABI_V1 || page != 0)
    return -1;
  /* A Core from before this extension only publishes the first 20 bytes. */
  if (host->size < sizeof(*host) || !host->get_touch_palm) {
    unavailable = 1;
    ui->row(ui->parent, "当前 Core 不支持", NULL, 0, CUBE_ROW_INFO);
    return 0;
  }
  int32_t value = host->get_touch_palm(host->owner);
  if (value < 0) {
    unavailable = 1;
    ui->row(ui->parent, "当前固件不支持", NULL, 0, CUBE_ROW_INFO);
    return 0;
  }
  unavailable = 0;
  disabled = value;
  ui->row(ui->parent, "关闭遮盖熄屏", NULL, TOGGLE,
          CUBE_ROW_SWITCH | (disabled ? CUBE_ROW_CHECKED : 0));
  return 0;
}

static int32_t event(uint32_t page, uint32_t action) {
  if (!host || page != 0 || action != TOGGLE || unavailable)
    return -1;
  int32_t next = !disabled;
  int32_t status = host->set_touch_palm(host->owner, (uint32_t)next);
  if (status >= 0)
    disabled = next;
  host->redraw(host->owner);
  return 0;
}

const cube_plugin_v1 cube_plugin = {
    .size = sizeof(cube_plugin_v1),
    .magic = CUBE_DESCRIPTOR_MAGIC,
    .abi = CUBE_ABI_V1,
    .id = "screen_cover",
    .page_count = 1,
    .activate = activate,
    .deactivate = deactivate,
    .title = title,
    .render = render,
    .event = event,
};
