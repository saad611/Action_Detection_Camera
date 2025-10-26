#include "rpc_link.h"
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>

static const struct device* uart_dev;

uint8_t rpc_crc(const rpc_frame_t* f){
    uint8_t c=0;
    c ^= f->cmd; c ^= f->len;
    for(int i=0;i<f->len;i++) c ^= f->payload[i];
    return c;
}

int rpc_link_init(void){
    uart_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
    return uart_dev ? 0 : -1;
}

int rpc_send(const rpc_frame_t* f){
    uart_poll_out(uart_dev, 0x5A);
    uart_poll_out(uart_dev, f->cmd);
    uart_poll_out(uart_dev, f->len);
    for(int i=0;i<f->len;i++) uart_poll_out(uart_dev, f->payload[i]);
    uart_poll_out(uart_dev, f->crc);
    return 0;
}

int rpc_recv(rpc_frame_t* f, int timeout_ms){
    uint8_t b; int32_t t=timeout_ms;
    while(t>0){
        if(uart_poll_in(uart_dev, &b)==0){
            if(b!=0x5A) continue;
            if(uart_poll_in(uart_dev, &f->cmd)!=0) return -1;
            if(uart_poll_in(uart_dev, &f->len)!=0) return -1;
            for(int i=0;i<f->len;i++) if(uart_poll_in(uart_dev, &f->payload[i])!=0) return -1;
            if(uart_poll_in(uart_dev, &f->crc)!=0) return -1;
            if(rpc_crc(f)!=f->crc) return -1;
            return 0;
        }
        k_sleep(K_MSEC(1)); t--;
    }
    return -1;
}
