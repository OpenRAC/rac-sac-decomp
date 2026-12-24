/* Tim2TakeSnapshot__FP12sceGsDispEnvT0Pc -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Saves the displayed picture as a TIM2 file, reading it back from video memory
 * line by line. With a second display environment the lines come from the two
 * fields in turn. The two 16-bit formats have a case each with the same body.
 */

typedef struct TIM2_FILEHEADER {
    unsigned char fileId[4];        /* 0x00 */
    unsigned char formatVersion;    /* 0x04 */
    unsigned char formatId;         /* 0x05 */
    unsigned short pictures;        /* 0x06 */
    unsigned char pad[8];           /* 0x08 */
} TIM2_FILEHEADER;

typedef struct GsTex0 {
    unsigned long tbp0 : 14;
    unsigned long tbw : 6;
    unsigned long psm : 6;
    unsigned long tw : 4;
    unsigned long th : 4;
    unsigned long tcc : 1;
    unsigned long tfx : 2;
    unsigned long cbp : 14;
    unsigned long cpsm : 4;
    unsigned long csm : 1;
    unsigned long csa : 5;
    unsigned long cld : 3;
} GsTex0;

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
    unsigned long gsTex0;           /* 0x18 */
    unsigned long gsTex1;           /* 0x20 */
    unsigned int gsTexaFbaPabe;     /* 0x28 */
    unsigned int gsTexClut;         /* 0x2C */
} TIM2_PICTUREHEADER;

typedef struct sceGsDispEnv {
    unsigned int pmode[2];          /* 0x00 */
    unsigned int smode2[2];           /* 0x08 */
    struct {
        unsigned int fbp : 9;
        unsigned int fbw : 6;
        unsigned int psm : 5;
        unsigned int pad20 : 12;
        unsigned int dbx : 11;
        unsigned int dby : 11;
        unsigned int pad54 : 10;
    } dispfb;                       /* 0x10 */
    struct {
        unsigned int dx : 12;
        unsigned int dy : 11;
        unsigned int magh : 4;
        unsigned int magv : 2;
        unsigned int pad29 : 3;
        unsigned int dw : 12;
        unsigned int dh : 11;
        unsigned int pad55 : 9;
    } display;                      /* 0x18 */
    unsigned int bgcolor[2];          /* 0x20 */
} sceGsDispEnv;

typedef struct sceGsStoreImage {
    unsigned int data[28];
} sceGsStoreImage __attribute__((aligned(16)));

extern const char D_FE_0012BC98[];
extern const char D_FE_0012BCB0[];

extern int sceOpen(const char *name, int flags, ...);
extern int sceWrite(int fd, void *buf, int nbytes);
extern int sceClose(int fd);
extern int printf(const char *fmt, ...);
extern int FlushCache(int operation);
extern int sceGsSetDefStoreImage(sceGsStoreImage *image, short sbp, short sbw, short spsm, short x, short y, short w, short h);
extern int sceGsExecStoreImage(sceGsStoreImage *image, void *dst);
extern int sceGsSyncPath(int mode, int timeout);
extern int func_FE_088D68(int format, int width);
extern int func_FE_088DF8(int size);

static __inline__ int IsEven(int n)
{
    return !(n & 1);
}

int Tim2TakeSnapshot__FP12sceGsDispEnvT0Pc(sceGsDispEnv *d0, sceGsDispEnv *d1, char *name)
{
    int i;
    int width;
    int height;
    int psm;
    int imageType;
    int rowBytes;
    int file;

    width = d0->display.dw / (unsigned int)(d0->display.magh + 1);
    height = d0->display.dh + 1;
    psm = d0->dispfb.psm;
    switch (psm) {
    case 0:
        rowBytes = width * 4;
        imageType = 3;
        break;
    case 1:
        rowBytes = width * 3;
        imageType = 2;
        break;
    case 2:
        rowBytes = width * 2;
        imageType = 1;
        break;
    case 10:
        rowBytes = width * 2;
        imageType = 1;
        break;
    default:
        printf(D_FE_0012BC98);
        return 0;
    }

    file = sceOpen(name, 0x202);
    if (file == -1) {
        printf(D_FE_0012BCB0);
        return 0;
    }

    {
        TIM2_FILEHEADER fileHeader;
        TIM2_PICTUREHEADER header;

        fileHeader.fileId[0] = 'T';
        fileHeader.fileId[1] = 'I';
        fileHeader.fileId[2] = 'M';
        fileHeader.fileId[3] = '2';
        fileHeader.formatVersion = 3;
        fileHeader.formatId = 0;
        fileHeader.pictures = 1;
        for (i = 0; i < 8; i++)
            fileHeader.pad[i] = 0;
        sceWrite(file, &fileHeader, sizeof(fileHeader));

        header.totalSize = rowBytes * height + sizeof(header);
        header.clutSize = 0;
        header.imageSize = rowBytes * height;
        header.headerSize = sizeof(header);
        header.clutColors = 0;
        header.pictFormat = 0;
        header.mipMapTextures = 1;
        header.clutType = 0;
        header.imageType = imageType;
        header.imageWidth = width;
        header.imageHeight = height;
        header.gsTex0 = 0;
        ((GsTex0 *)&header.gsTex0)->tbw = func_FE_088D68(psm, width);
        ((GsTex0 *)&header.gsTex0)->psm = psm;
        ((GsTex0 *)&header.gsTex0)->tw = func_FE_088DF8(width);
        ((GsTex0 *)&header.gsTex0)->th = func_FE_088DF8(height);
        header.gsTex1 = 0;
        header.gsTexaFbaPabe = 0;
        header.gsTexClut = 0;
        sceWrite(file, &header, sizeof(header));
    }

    for (i = 0; i < height; i++) {
        unsigned char line[4096] __attribute__((aligned(16)));
        sceGsStoreImage image;

        if (d1 != 0) {
            if (IsEven(i)) {
                sceGsSetDefStoreImage(&image, d0->dispfb.fbp * 32, d0->dispfb.fbw, psm,
                    d0->dispfb.dbx, d0->dispfb.dby + i / 2, width, 1);
            } else {
                sceGsSetDefStoreImage(&image, d1->dispfb.fbp * 32, d1->dispfb.fbw, psm,
                    d1->dispfb.dbx, d1->dispfb.dby + i / 2, width, 1);
            }
        } else {
            sceGsSetDefStoreImage(&image, d0->dispfb.fbp * 32, d0->dispfb.fbw, psm,
                d0->dispfb.dbx, d0->dispfb.dby + i, width, 1);
        }
        FlushCache(0);
        sceGsExecStoreImage(&image, line);
        sceGsSyncPath(0, 0);
        sceWrite(file, line, rowBytes);
    }
    sceClose(file);
    return 1;
}
