SUMMARY = "NextCam V4L2 capture app"
LICENSE = "MIT"
SRC_URI = "file://nextcam_capture.c                file://CMakeLists.txt"
S = "${WORKDIR}"

inherit cmake pkgconfig

DEPENDS += "gstreamer1.0 gstreamer1.0-plugins-base gstreamer1.0-plugins-good"

do_install() {
    install -d ${D}${bindir}
    install -m 0755 nextcam_capture ${D}${bindir}/nextcam-capture
}
