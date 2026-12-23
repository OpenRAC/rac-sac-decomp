/* Tim2LoadClut__FP18TIM2_PICTUREHEADERUi -- 876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the palette of a TIM2 picture to the memory of the graphics chip, at the given
 * address or at the one stored in the picture. Returns 0 when the palette and image
 * types do not go together.
 */

enum {
    TIM2_RGB16 = 1,
    TIM2_RGB24 = 2,
    TIM2_RGB32 = 3,
    TIM2_IDTEX4 = 4,
    TIM2_IDTEX8 = 5
};

/* The palette is stored in the linear order. */
#define CLUT_LINEAR 0x80
/* The 16-colour palettes are stored one after the other. */
#define CLUT_COMPOUND 0x40
#define CLUT_AND_IMAGE(clut, image) (((clut) << 8) | (image))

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

typedef struct sceGsLoadImage {
    int words[24];
} sceGsLoadImage;

extern const char D_FE_0012BC60[];

extern void func_FE_088BF8(int format, int address, int bufferWidth, int width, int height, char *pixels);
extern int sceGsSetDefLoadImage(sceGsLoadImage *image, short dbp, short dbw, short dpsm, short x, short y, short w, short h);
extern int FlushCache(int);
extern int sceGsExecLoadImage(sceGsLoadImage *image, void *source);
extern int sceGsSyncPath(int mode, int timeout);
extern int printf(const char *fmt, ...);

unsigned int Tim2LoadClut__FP18TIM2_PICTUREHEADERUi(TIM2_PICTUREHEADER *picture, unsigned int address)
{
    int i;
    sceGsLoadImage load;
    int format;
    char *clut;

    if (picture->clutType == 0)
        return 1;
    if ((picture->clutType & 0x3F) == TIM2_RGB16)
        format = 2;
    else if ((picture->clutType & 0x3F) == TIM2_RGB24)
        format = 1;
    else
        format = 0;
    picture->tex0.CPSM = format;
    picture->tex0.CSM = 0;
    picture->tex0.CSA = 0;
    picture->tex0.CLD = 1;
    if ((int)address == -1)
        address = picture->tex0.CBP;
    else
        picture->tex0.CBP = address;
    clut = (char *)picture + picture->headerSize + picture->imageSize;
    switch ((picture->clutType << 8) | picture->imageType) {
    case CLUT_AND_IMAGE(TIM2_RGB16 | CLUT_COMPOUND, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB24 | CLUT_COMPOUND, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB32 | CLUT_COMPOUND, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB16, TIM2_IDTEX8):
    case CLUT_AND_IMAGE(TIM2_RGB24, TIM2_IDTEX8):
    case CLUT_AND_IMAGE(TIM2_RGB32, TIM2_IDTEX8):
        func_FE_088BF8(format, address, 1, 16, picture->clutColors / 16, clut);
        break;
    case CLUT_AND_IMAGE(TIM2_RGB16, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB24, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB32, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB16 | CLUT_LINEAR, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB24 | CLUT_LINEAR, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB32 | CLUT_LINEAR, TIM2_IDTEX4):
    case CLUT_AND_IMAGE(TIM2_RGB16 | CLUT_LINEAR, TIM2_IDTEX8):
    case CLUT_AND_IMAGE(TIM2_RGB24 | CLUT_LINEAR, TIM2_IDTEX8):
    case CLUT_AND_IMAGE(TIM2_RGB32 | CLUT_LINEAR, TIM2_IDTEX8):
        for (i = 0; i < picture->clutColors / 16; i++) {
            sceGsSetDefLoadImage(&load, address, 1, format, (i & 1) << 3, (i >> 1) << 1, 8, 2);
            FlushCache(0);
            sceGsExecLoadImage(&load, clut);
            sceGsSyncPath(0, 0);
            if ((picture->clutType & 0x3F) == TIM2_RGB16)
                clut += 2 * 16;
            else if ((picture->clutType & 0x3F) == TIM2_RGB24)
                clut += 3 * 16;
            else
                clut += 4 * 16;
        }
        break;
    default:
        printf(D_FE_0012BC60, picture->clutType, picture->imageType);
        return 0;
    }
    return 1;
}
