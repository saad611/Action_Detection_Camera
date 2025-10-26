# NextCam — Wireless Camera Firmware Platform

A production-grade scaffold for **wireless camera systems** that blends **Embedded Linux**
(high-performance imaging, MIPI CSI/DSI, LTE/Wi‑Fi) with a **Zephyr RTOS** coprocessor
(low-power, sensors, PMIC).

## Targets
- **SoC (Linux):** i.MX8M Mini / RK3566 / Jetson Nano-class with MIPI CSI-2 / DSI.
- **Coprocessor (Zephyr):** STM32L4 / nRF52840 (low-power control, sensor hub).

## Features
- MIPI CSI-2 camera bring-up via V4L2; **GStreamer** encode (H.264/H.265) + RTSP.
- LTE/NB‑IoT modem control (PPP/QMI) with robust reconnect & metrics.
- Coprocessor RPC over UART/SPI (protobuf-lite style framing).
- Power/thermal policy: DVFS hints, PMIC rails, camera power gating.
- OTA hooks (A/B slots on Linux; MCU secure boot stub).

See `docs/ARCHITECTURE.md` for the full component view.
