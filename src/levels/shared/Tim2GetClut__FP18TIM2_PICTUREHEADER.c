/* Tim2GetClut__FP18TIM2_PICTUREHEADER -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the palette of a TIM2 picture, which follows its header and image, or
 * zero when the picture has none.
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
} TIM2_PICTUREHEADER;

unsigned char *Tim2GetClut__FP18TIM2_PICTUREHEADER(TIM2_PICTUREHEADER *picture)
{
    if (picture->clutColors == 0)
        return 0;
    return (unsigned char *)picture + picture->headerSize + picture->imageSize;
}
