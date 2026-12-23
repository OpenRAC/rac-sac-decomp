/* Tim2GetTextureColor__FP18TIM2_PICTUREHEADERiiii -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the 32-bit colour of one texel of a picture's mipmap level,
 * going through the given colour table for the indexed formats.
 */

typedef struct TIM2_PICTUREHEADER {
    unsigned int totalSize;      /* 0x00 */
    unsigned int clutSize;       /* 0x04 */
    unsigned int imageSize;      /* 0x08 */
    unsigned short headerSize;   /* 0x0C */
    unsigned short clutColors;   /* 0x0E */
    unsigned char pictFormat;    /* 0x10 */
    unsigned char mipMapCount;   /* 0x11 */
    unsigned char clutType;      /* 0x12 */
    unsigned char imageType;     /* 0x13 */
    unsigned short imageWidth;   /* 0x14 */
    unsigned short imageHeight;  /* 0x16 */
} TIM2_PICTUREHEADER;

enum { TIM2_NONE, TIM2_RGB16, TIM2_RGB24, TIM2_RGB32, TIM2_IDTEX4, TIM2_IDTEX8 };

extern unsigned char *Tim2GetImage__FP18TIM2_PICTUREHEADERi(TIM2_PICTUREHEADER *picture, int level);
extern unsigned int Tim2GetTexel__FP18TIM2_PICTUREHEADERiii(TIM2_PICTUREHEADER *picture, int level, int x, int y);
extern unsigned int Tim2GetClutColor__FP18TIM2_PICTUREHEADERii(TIM2_PICTUREHEADER *picture, int clut, int index);

static __inline__ unsigned int PackColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    unsigned int color = a << 24;

    color = color | (g << 16);
    return (color | (b << 8)) | r;
}

unsigned int Tim2GetTextureColor__FP18TIM2_PICTUREHEADERiiii(TIM2_PICTUREHEADER *picture, int level, int clut, int x, int y)
{
    unsigned int texel;

    if (Tim2GetImage__FP18TIM2_PICTUREHEADERi(picture, level) == 0) {
        return 0;
    }
    texel = Tim2GetTexel__FP18TIM2_PICTUREHEADERiii(picture, level, x >> level, y >> level);
    switch (picture->imageType) {
    case TIM2_RGB16:
        return PackColor((texel << 3) & 0xF8, (texel >> 2) & 0xF8, (texel >> 7) & 0xF8, (texel >> 8) & 0x80);
    case TIM2_RGB24:
        return (0x80 << 24) | (texel & 0xFFFFFF);
    case TIM2_RGB32:
        return texel;
    case TIM2_IDTEX4:
    case TIM2_IDTEX8:
        return Tim2GetClutColor__FP18TIM2_PICTUREHEADERii(picture, clut, texel);
    }
    return 0;
}
