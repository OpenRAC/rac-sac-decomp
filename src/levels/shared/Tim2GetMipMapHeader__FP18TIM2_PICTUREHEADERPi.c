/* Tim2GetMipMapHeader__FP18TIM2_PICTUREHEADERPi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the mipmap header behind the header of a TIM2 picture, or zero when the
 * picture has a single level, and stores the size of that header.
 */

typedef struct TIM2_PICTUREHEADER {
    unsigned int totalSize;         /* 0x00 */
    unsigned int clutSize;          /* 0x04 */
    unsigned int imageSize;         /* 0x08 */
    unsigned short headerSize;      /* 0x0C */
    unsigned short clutColors;      /* 0x0E */
    unsigned char pictFormat;       /* 0x10 */
    unsigned char mipMapTextures;   /* 0x11 */
    unsigned char clutType;         /* 0x12 */
    unsigned char imageType;        /* 0x13 */
    unsigned short imageWidth;      /* 0x14 */
    unsigned short imageHeight;     /* 0x16 */
    char pad_18[0x18];
} TIM2_PICTUREHEADER;

typedef struct TIM2_MIPMAPHEADER TIM2_MIPMAPHEADER;

extern const signed char D_FE_0012BBD8[];

TIM2_MIPMAPHEADER *Tim2GetMipMapHeader__FP18TIM2_PICTUREHEADERPi(TIM2_PICTUREHEADER *picture, int *pSize)
{
    TIM2_MIPMAPHEADER *header = 0;

    if (picture->mipMapTextures > 1)
        header = (TIM2_MIPMAPHEADER *)(picture + 1);
    if (pSize != 0)
        *pSize = D_FE_0012BBD8[picture->mipMapTextures];
    return header;
}
