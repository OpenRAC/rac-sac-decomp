/* Tim2SetTexel__FP18TIM2_PICTUREHEADERiiiUi -- 496 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the raw value of a texel of a TIM2 picture and returns the value it had.
 * Outside the picture nothing is written and the result is zero.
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

unsigned int Tim2SetTexel__FP18TIM2_PICTUREHEADERiiiUi(TIM2_PICTUREHEADER *picture, int level, int x, int y, unsigned int texel)
{
    unsigned char *image;
    int width;
    int height;
    int index;
    unsigned int old;

    image = Tim2GetImage__FP18TIM2_PICTUREHEADERi(picture, level);
    if (image == 0)
        return 0;
    Tim2GetMipMapPictureSize__FP18TIM2_PICTUREHEADERiPiT2(picture, level, &width, &height);
    if (x > width || y > height)
        return 0;
    index = y * width + x;
    switch (picture->imageType) {
    case 1: {
        unsigned int color;

        color = (image[index * 2 + 1] << 8) | image[index * 2];
        image[index * 2] = texel;
        image[index * 2 + 1] = texel >> 8;
        return color;
    }
    case 2: {
        unsigned int color;

        color = (image[index * 3 + 2] << 16) | (image[index * 3 + 1] << 8) | image[index * 3];
        image[index * 3] = texel;
        image[index * 3 + 1] = texel >> 8;
        image[index * 3 + 2] = texel >> 16;
        return color;
    }
    case 3: {
        unsigned int color;

        color = image[index * 4 + 3] << 24;
        color |= image[index * 4 + 2] << 16;
        color |= image[index * 4 + 1] << 8;
        color |= image[index * 4];
        image[index * 4] = texel;
        image[index * 4 + 1] = texel >> 8;
        image[index * 4 + 2] = texel >> 16;
        image[index * 4 + 3] = texel >> 24;
        return color;
    }
    case 4:
        if (x & 1) {
            old = image[index / 2] >> 4;
            image[index / 2] = (texel << 4) | old;
        } else {
            old = image[index / 2] & 0xF;
            image[index / 2] = (old << 4) | texel;
        }
        return old;
    case 5:
        old = image[index];
        image[index] = texel;
        return old;
    }
    return 0;
}
