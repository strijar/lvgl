#ifndef LACON_CAPTURE_H
#define LACON_CAPTURE_H
#include "lvgl.h"
#define LODEPNG_NO_COMPILE_CPP
#include "src/libs/lodepng/lodepng.h"
#include <stdio.h>
#include <stdlib.h>
static bool capture(const lv_draw_buf_t *buffer,const char *directory,unsigned scene)
{
    unsigned w=buffer->header.w,h=buffer->header.h;
    uint8_t *rgba=(uint8_t *)malloc((size_t)w*h*4);
    if(!rgba) return false;
    for(unsigned y=0;y<h;++y) for(unsigned x=0;x<w;++x) {
        const uint8_t *src=buffer->data+y*buffer->header.stride+x*4;
        uint8_t *dst=rgba+((size_t)y*w+x)*4;
        dst[0]=src[2];dst[1]=src[1];dst[2]=src[0];dst[3]=255;
    }
    unsigned char *png=NULL; size_t size=0;
    char raw_path[1024];
    int raw_n=snprintf(raw_path,sizeof(raw_path),"%s/scene-%u.rgba",directory,scene);
    FILE *raw=NULL;
    if(raw_n>=0 && (size_t)raw_n<sizeof(raw_path)) raw=fopen(raw_path,"wb");
    bool raw_ok=raw && fwrite(rgba,1,(size_t)w*h*4,raw)==(size_t)w*h*4;
    if(raw && fclose(raw)) raw_ok=false;
    if(!raw_ok) { free(rgba); return false; }
    unsigned error=lodepng_encode32(&png,&size,rgba,w,h);
    char path[1024]; int n=snprintf(path,sizeof(path),"%s/scene-%u.png",directory,scene);
    FILE *file=NULL;
    if(!error && n>=0 && (size_t)n<sizeof(path)) file=fopen(path,"wb");
    bool ok=file && fwrite(png,1,size,file)==size;
    if(file && fclose(file)) ok=false;
    lv_free(png);free(rgba);return ok;
}
#endif
