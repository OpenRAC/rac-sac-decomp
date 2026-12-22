/* Tim2GetTexel__FP18TIM2_PICTUREHEADERiii -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the raw value of a texel of a TIM2 picture: a colour, or an index into its
 * palette. Outside the picture it is zero.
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
} TIM2_PICTUREHEADER;

extern unsigned char *Tim2GetImage__FP18TIM2_PICTUREHEADERi(TIM2_PICTUREHEADER *picture, int level);
extern int Tim2GetMipMapPictureSize__FP18TIM2_PICTUREHEADERiPiT2(TIM2_PICTUREHEADER *picture, int level, int *pWidth, int *pHeight);

unsigned int Tim2GetTexel__FP18TIM2_PICTUREHEADERiii(TIM2_PICTUREHEADER *picture, int level, int x, int y)
{
    unsigned char *image;
    int width;
    int height;
    int index;
    unsigned int texel;

    image = Tim2GetImage__FP18TIM2_PICTUREHEADERi(picture, level);
    if (image == 0)
        return 0;
    Tim2GetMipMapPictureSize__FP18TIM2_PICTUREHEADERiPiT2(picture, level, &width, &height);
    if (x > width || y > height)
        return 0;
    index = y * width + x;
    switch (picture->imageType) {
    case 1:
        return (image[index * 2 + 1] << 8) | image[index * 2];
    case 2:
        return (image[index * 3 + 2] << 16) | (image[index * 3 + 1] << 8) | image[index * 3];
    case 3:
        texel = image[index * 4 + 3] << 24;
        texel |= image[index * 4 + 2] << 16;
        texel |= image[index * 4 + 1] << 8;
        texel |= image[index * 4];
        return texel;
    case 4:
        if (x & 1)
            return image[index / 2] >> 4;
        else
            return image[index / 2] & 0xF;
    case 5:
        return image[index];
    }
    return 0;
}
