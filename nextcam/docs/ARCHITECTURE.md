# Architecture

```
+----------------+        SPI/UART        +---------------------+
|  Linux SoC     | <--------------------> |  Zephyr Coprocessor |
|  (i.MX8M/RK)   |                        |  (STM32L4/nRF52)    |
+----------------+                        +---------------------+
| V4L2 Camera    |                        | PMIC / GPIO control |
| GStreamer      |                        | Low-power policies  |
| LTE Manager    |                        | Sensor fusion (IMU) |
| RTSP Server    |                        | Watchdog supervisor |
+----------------+                        +---------------------+
      |  MIPI-CSI2
      v
  [Camera Module IMX219/IMX477]
```
