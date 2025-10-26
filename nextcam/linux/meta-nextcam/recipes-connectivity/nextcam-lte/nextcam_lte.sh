#!/bin/sh
if command -v mmcli >/dev/null 2>&1; then
  echo "[LTE] Using ModemManager"
  mmcli -L || true
  mmcli -m 0 --simple-connect="apn=${APN:-internet}" || true
  nmcli connection up gsm || true
else
  echo "[LTE] Using pppd (placeholder)"
  echo "chat -V -f /etc/chatscripts/quectel.chat; pppd call quectel-ppp"
fi
