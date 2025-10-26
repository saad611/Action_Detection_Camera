SUMMARY = "NextCam system integration"
LICENSE = "MIT"

SRC_URI += "         file://nextcam-rtsp.service         file://nextcam-lte.service     "

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/nextcam-rtsp.service ${D}${systemd_system_unitdir}/
    install -m 0644 ${WORKDIR}/nextcam-lte.service ${D}${systemd_system_unitdir}/
}
