#include "power_ctrl.h"
#include <zephyr/drivers/gpio.h>

#define CAM_EN_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec cam_en = GPIO_DT_SPEC_GET(CAM_EN_NODE, gpios);

void power_ctrl_init(void){
    if(device_is_ready(cam_en.port)){
        gpio_pin_configure_dt(&cam_en, GPIO_OUTPUT_INACTIVE);
    }
}

void power_camera_on(void){ gpio_pin_set_dt(&cam_en, 1); }
void power_camera_off(void){ gpio_pin_set_dt(&cam_en, 0); }
void power_set_soc_hint(int lvl){ (void)lvl; }
