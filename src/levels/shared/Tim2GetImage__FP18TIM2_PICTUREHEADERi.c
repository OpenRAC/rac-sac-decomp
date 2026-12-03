/* Locate the image data for the requested mip level. */

struct Tim2PictureHeader {
    unsigned char prefix[0xC];
    unsigned short headerSize;
    unsigned char unknown[3];
    unsigned char mipCount;
    unsigned char rest[0x2E];
    unsigned int mipSizes[0];
};

unsigned char *Tim2GetImage__FP18TIM2_PICTUREHEADERi(
    struct Tim2PictureHeader *picture, int level)
{
    unsigned char *image;
    unsigned int *mipSizes;

    if (picture->mipCount <= level)
        return 0;
    image = (unsigned char *)picture + picture->headerSize;
    if (picture->mipCount == 1)
        return image;
    mipSizes = picture->mipSizes;
    if (level > 0) {
        do {
            unsigned int size = *mipSizes;
            --level;
            ++mipSizes;
            image += size;
        } while (level);
    }
    return image;
}
