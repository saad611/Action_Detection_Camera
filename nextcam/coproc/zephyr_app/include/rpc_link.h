#pragma once
#include <stdint.h>
typedef enum { RPC_PING=1, RPC_CAM_PWR=2, RPC_GET_STATS=3 } rpc_cmd_t;
typedef struct { uint8_t cmd; uint8_t len; uint8_t payload[32]; uint8_t crc; } __attribute__((packed)) rpc_frame_t;
int  rpc_link_init(void);
int  rpc_send(const rpc_frame_t* f);
int  rpc_recv(rpc_frame_t* f, int timeout_ms);
uint8_t rpc_crc(const rpc_frame_t* f);
