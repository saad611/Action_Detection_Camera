#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include "rpc_link.h"
#include "power_ctrl.h"
#include "sensor_hub.h"

void main(void){
    power_ctrl_init();
    sensor_hub_init();
    rpc_link_init();

    power_camera_on();

    while (1){
        rpc_frame_t f={0};
        if(rpc_recv(&f, 100) == 0){
            if(f.cmd == RPC_PING){
                rpc_frame_t r = {.cmd=RPC_PING,.len=1,.payload={0xAA}};
                r.crc = rpc_crc(&r); rpc_send(&r);
            } else if(f.cmd == RPC_CAM_PWR && f.len>=1){
                if(f.payload[0]) power_camera_on(); else power_camera_off();
            } else if(f.cmd == RPC_GET_STATS){
                imu_sample_t s; sensor_read_imu(&s);
                rpc_frame_t r = {.cmd=RPC_GET_STATS,.len=6};
                r.payload[0]=s.ax>>8; r.payload[1]=s.ax&0xFF;
                r.payload[2]=s.ay>>8; r.payload[3]=s.ay&0xFF;
                r.payload[4]=s.temp>>8; r.payload[5]=s.temp&0xFF;
                r.crc = rpc_crc(&r); rpc_send(&r);
            }
        }
        k_sleep(K_MSEC(10));
    }
}
