#include "sensor_hub.h"
#include <string.h>
void sensor_hub_init(void){}
int  sensor_read_imu(imu_sample_t* s){ memset(s,0,sizeof(*s)); s->temp=250; return 0; }
int  sensor_read_temp(int16_t* t){ *t=250; return 0; }
