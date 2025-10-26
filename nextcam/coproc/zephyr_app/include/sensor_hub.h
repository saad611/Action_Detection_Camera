#pragma once
#include <stdint.h>
typedef struct { int16_t ax,ay,az; int16_t gx,gy,gz; int16_t temp; } imu_sample_t;
void sensor_hub_init(void);
int  sensor_read_imu(imu_sample_t* s);
int  sensor_read_temp(int16_t* t);
