# Validation Plan

- **Latency:** sensor -> H.264 encoder -> RTP egress < 120 ms target.
- **Uplink robustness:** LTE reconnect < 30 s after link loss; exponential backoff.
- **Thermal:** sustained encode at ambient 45°C without thermal throttle (or graceful FPS drop).
- **Power:** idle < 1.5 W; active stream < 3.5 W (platform-dependent).
- **EMI/EMC:** CISPR 22 pre-scan; check MIPI emissions near RF bands.
