/* Tim2GetMipMapPictureSize__FP18TIM2_PICTUREHEADERiPiT2 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size in bytes, rounded up to 16, of a mipmap level of a TIM2 picture, and its
 * width and height when they are asked for.
 */

typedef struct TIM2_PICTUREHEADER {
    unsigned int totalSize;
    unsigned int clutSize;
    unsigned int imageSize;
    unsigned short headerSize;
    unsigned short clutColors;
    unsigned char pictFormat;
    unsigned char mipMapTextures;
    unsigned char clutType;
    unsigned char imageType;
    unsigned short imageWidth;
    unsigned short imageHeight;
} TIM2_PICTUREHEADER;

int Tim2GetMipMapPictureSize__FP18TIM2_PICTUREHEADERiPiT2(TIM2_PICTUREHEADER *picture, int level, int *pWidth, int *pHeight)
{
    int width;
    int height;
    int size;

    width = picture->imageWidth >> level;
    height = picture->imageHeight >> level;
    if (pWidth != 0)
        *pWidth = width;
    if (pHeight != 0)
        *pHeight = height;
    size = width * height;
    switch (picture->imageType) {
    case 1:
        size *= 2;
        break;
    case 2:
        size *= 3;
        break;
    case 3:
        size *= 4;
        break;
    case 4:
        size /= 2;
        break;
    case 5:
        break;
    }
    return (size + 15) & ~15;
}
