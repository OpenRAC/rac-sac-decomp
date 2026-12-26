/* Tim2GetClutColor__FP18TIM2_PICTUREHEADERii -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one colour of a palette of a TIM2 picture and returns it as 32 bits, with green
 * and blue in each other's place, as in the function that sets a colour. The
 * number of the colour is changed for the palettes that the console stores in swapped
 * blocks of eight. Returns 0 when the picture has no such palette or colour.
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

extern unsigned char *Tim2GetClut__FP18TIM2_PICTUREHEADER(TIM2_PICTUREHEADER *picture);

unsigned int Tim2GetClutColor__FP18TIM2_PICTUREHEADERii(TIM2_PICTUREHEADER *picture, int clut, int n)
{
    unsigned char *pClut;
    unsigned char r, g, b, a;
    int index;

    pClut = Tim2GetClut__FP18TIM2_PICTUREHEADER(picture);
    if (pClut == 0)
        return 0;

    switch (picture->imageType) {
    case 4:
        index = clut * 16 + n;
        break;
    case 5:
        index = clut * 256 + n;
        break;
    default:
        return 0;
    }
    if (index > picture->clutColors)
        return 0;

    switch ((picture->clutType << 8) | picture->imageType) {
    case 0x4104:
    case 0x4204:
    case 0x4304:
    case 0x105:
    case 0x205:
    case 0x305:
        if ((index & 0x1F) >= 8) {
            if ((index & 0x1F) < 16)
                index += 8;
            else if ((index & 0x1F) < 24)
                index -= 8;
        }
    }

    switch (picture->clutType & 0x3F) {
    case 1:
        r = pClut[index * 2] << 3;
        g = (((pClut[index * 2 + 1] << 8) | pClut[index * 2]) >> 2) & 0xF8;
        b = (((pClut[index * 2 + 1] << 8) | pClut[index * 2]) >> 7) & 0xF8;
        a = (((pClut[index * 2 + 1] << 8) | pClut[index * 2]) >> 8) & 0x80;
        break;
    case 2:
        r = pClut[index * 3];
        g = pClut[index * 3 + 1];
        b = pClut[index * 3 + 2];
        a = 0x80;
        break;
    case 3:
        r = pClut[index * 4];
        g = pClut[index * 4 + 1];
        b = pClut[index * 4 + 2];
        a = pClut[index * 4 + 3];
        break;
    default:
        r = 0;
        g = 0;
        b = 0;
        a = 0;
        break;
    }
    return (a << 24) | (g << 16) | (b << 8) | r;
}
