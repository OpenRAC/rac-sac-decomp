/* Tim2SetClutColor__FP18TIM2_PICTUREHEADERiiUi -- 624 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Replaces a palette colour of a TIM2 picture and returns the one it had. The
 * palettes in the swizzled order of the GS have their index adjusted first.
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

unsigned int Tim2SetClutColor__FP18TIM2_PICTUREHEADERiiUi(TIM2_PICTUREHEADER *picture, int clut, int n, unsigned int color)
{
    unsigned char *pClut;
    unsigned char r, g, b, a;
    unsigned int newR, newG, newB, newA;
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
        newR = (color >> 3) & 0x1F;
        newG = (color >> 6) & 0x3E0;
        newB = (color >> 9) & 0x7C00;
        newA = (color >> 31) ? 1 : 0;
        pClut[index * 2] = newR | newG;
        pClut[index * 2 + 1] = ((newA << 15) | newB | newG) >> 8;
        break;
    case 2:
        r = pClut[index * 3];
        g = pClut[index * 3 + 1];
        b = pClut[index * 3 + 2];
        a = 0x80;
        pClut[index * 3] = color;
        pClut[index * 3 + 1] = color >> 8;
        pClut[index * 3 + 2] = color >> 16;
        break;
    case 3:
        r = pClut[index * 4];
        g = pClut[index * 4 + 1];
        b = pClut[index * 4 + 2];
        a = pClut[index * 4 + 3];
        pClut[index * 4] = color;
        pClut[index * 4 + 1] = color >> 8;
        pClut[index * 4 + 2] = color >> 16;
        pClut[index * 4 + 3] = color >> 24;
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
