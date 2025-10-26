#pragma once
#include <stdint.h>
void power_ctrl_init(void);
void power_camera_on(void);
void power_camera_off(void);
void power_set_soc_hint(int perf_level);
