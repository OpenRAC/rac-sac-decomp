/* Tim2LoadImage__FP18TIM2_PICTUREHEADERUi -- 860 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the image of a TIM2 picture and its mipmaps to the memory of the graphics chip,
 * at the given address or at the addresses stored in the picture, and returns the
 * address after the last one.
 */

typedef struct GsTex0 {
    unsigned long long TBP0 : 14;
    unsigned long long TBW : 6;
    unsigned long long PSM : 6;
    unsigned long long TW : 4;
    unsigned long long TH : 4;
    unsigned long long TCC : 1;
    unsigned long long TFX : 2;
    unsigned long long CBP : 14;
    unsigned long long CPSM : 4;
    unsigned long long CSM : 1;
    unsigned long long CSA : 5;
    unsigned long long CLD : 3;
} GsTex0;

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
    GsTex0 tex0;
    unsigned long long tex1;
    unsigned int texaFbaPabe;
    unsigned int texClut;
} TIM2_PICTUREHEADER;

typedef struct TIM2_MIPMAPHEADER {
    unsigned long long miptbp1;
    unsigned long long miptbp2;
    unsigned int imageSize[1];
} TIM2_MIPMAPHEADER;

extern const int D_FE_0012BC48[];

extern void func_FE_088BF8(int format, int address, int bufferWidth, int width, int height, char *pixels);
extern int func_FE_088D68(int format, int width);
extern int func_FE_088DD8(int format, int width, int height);

unsigned int Tim2LoadImage__FP18TIM2_PICTUREHEADERUi(TIM2_PICTUREHEADER *picture, unsigned int address)
{
    if (picture->mipMapTextures > 0) {
        int i;
        int format;
        char *image;
        int width;
        int height;
        int bufferWidth;

        format = D_FE_0012BC48[picture->imageType - 1];
        picture->tex0.PSM = format;
        width = picture->imageWidth;
        height = picture->imageHeight;
        image = (char *)picture + picture->headerSize;
        if ((int)address == -1) {
            address = picture->tex0.TBP0;
            bufferWidth = picture->tex0.TBW;
            func_FE_088BF8(format, address, bufferWidth, width, height, image);
        } else {
            bufferWidth = func_FE_088D68(format, width);
            picture->tex0.TBP0 = address;
            picture->tex0.TBW = bufferWidth;
            func_FE_088BF8(format, address, bufferWidth, width, height, image);
            address += func_FE_088DD8(format, width, height);
        }
        if (picture->mipMapTextures > 1) {
            TIM2_MIPMAPHEADER *mipmap;

            mipmap = (TIM2_MIPMAPHEADER *)(picture + 1);
            if ((int)address != -1) {
                mipmap->miptbp1 = 0;
                mipmap->miptbp2 = 0;
            }
            image = (char *)picture + picture->headerSize;
            for (i = 1; i < picture->mipMapTextures; i++) {
                width = width / 2;
                height = height / 2;
                image = image + mipmap->imageSize[i - 1];
                if ((int)address == -1) {
                    int mipmapAddress;

                    if (i < 4) {
                        mipmapAddress = (mipmap->miptbp1 >> ((i - 1) * 20)) & 0x3FFF;
                        bufferWidth = (mipmap->miptbp1 >> ((i - 1) * 20 + 14)) & 0x3F;
                    } else {
                        mipmapAddress = (mipmap->miptbp2 >> ((i - 4) * 20)) & 0x3FFF;
                        bufferWidth = (mipmap->miptbp2 >> ((i - 4) * 20 + 14)) & 0x3F;
                    }
                    func_FE_088BF8(format, mipmapAddress, bufferWidth, width, height, image);
                } else {
                    bufferWidth = func_FE_088D68(format, width);
                    if (i < 4) {
                        mipmap->miptbp1 |= ((unsigned long long)address) << ((i - 1) * 20);
                        mipmap->miptbp1 |= ((unsigned long long)bufferWidth) << ((i - 1) * 20 + 14);
                    } else {
                        mipmap->miptbp2 |= ((unsigned long long)address) << ((i - 4) * 20);
                        mipmap->miptbp2 |= ((unsigned long long)bufferWidth) << ((i - 4) * 20 + 14);
                    }
                    func_FE_088BF8(format, address, bufferWidth, width, height, image);
                    address += func_FE_088DD8(format, width, height);
                }
            }
        }
    }
    return address;
}
