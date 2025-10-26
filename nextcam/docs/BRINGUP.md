# Bring-up Checklist

## Power & RF
- Validate all rails, PMIC I2C, current draw at idle / encode / TX.
- LTE antenna VSWR/S11 check; isolation to MIPI lanes; shielding review.

## Camera (MIPI CSI-2)
- Confirm sensor clock (XCLK), I2C ID, VSYNC/HSYNC presence (if exposed).
- Tune D-PHY HS/LP timings; verify lane mapping in device tree.
- Check first frames via `nextcam-capture --dump` and v4l2-ctl.

## LTE / Connectivity
- `nextcam-lte.service` connects; APN, band lock optional; throughput smoke test.
- RTSP stream on LAN/LTE reachable; jitter within target.

## Coprocessor
- RPC link up; watchdog kicks; PMIC rails toggled on camera open/close.
- Deep-sleep current measured with SoC suspend vs coproc policies.
