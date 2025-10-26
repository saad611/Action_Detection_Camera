SUMMARY = "NextCam LTE helper scripts"
LICENSE = "MIT"
SRC_URI = "file://nextcam_lte.sh"
S = "${WORKDIR}"

do_install() {
    install -d ${D}${bindir}
    install -m 0755 nextcam_lte.sh ${D}${bindir}/nextcam-lte
}
