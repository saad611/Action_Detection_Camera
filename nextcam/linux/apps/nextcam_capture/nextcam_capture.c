#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv){
    int w=1920,h=1080,fps=30,bit=4000000;
    int rtsp=0; const char* dev="/dev/video0";
    for(int i=1;i<argc;i++){
        if(!strcmp(argv[i],"--width") && i+1<argc) w=atoi(argv[++i]);
        else if(!strcmp(argv[i],"--height") && i+1<argc) h=atoi(argv[++i]);
        else if(!strcmp(argv[i],"--fps") && i+1<argc) fps=atoi(argv[++i]);
        else if(!strcmp(argv[i],"--bitrate") && i+1<argc) bit=atoi(argv[++i]);
        else if(!strcmp(argv[i],"--device") && i+1<argc) dev=argv[++i];
        else if(!strcmp(argv[i],"--rtsp")) rtsp=1;
    }
    if(rtsp){
        char cmd[1024];
        snprintf(cmd,sizeof(cmd),
            "gst-launch-1.0 v4l2src device=%s ! video/x-raw,width=%d,height=%d,framerate=%d/1 "
            "! videoconvert ! x264enc bitrate=%d tune=zerolatency speed-preset=ultrafast "
            "! rtph264pay config-interval=1 pt=96 ! udpsink host=224.1.1.1 port=5004 auto-multicast=true",
            dev,w,h,fps,bit/1000);
        printf("Launching: %s\n", cmd);
        return system(cmd);
    }else{
        char cmd[1024];
        snprintf(cmd,sizeof(cmd),
            "gst-launch-1.0 v4l2src device=%s ! video/x-raw,width=%d,height=%d,framerate=%d/1 "
            "! autovideosink", dev,w,h,fps);
        printf("Launching: %s\n", cmd);
        return system(cmd);
    }
}
