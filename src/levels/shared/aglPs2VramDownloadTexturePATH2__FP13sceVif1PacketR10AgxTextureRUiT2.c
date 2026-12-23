/* aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2 -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads the mip levels and the palette of a texture to video memory through
 * PATH2, unless it is the texture uploaded last, and patches the addresses
 * into its GS register values.
 */

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AgxTextureEntry {
    void *data;                 /* 0x00 */
    unsigned short quadwords;   /* 0x04 */
    unsigned short vramSize;    /* 0x06 */
    unsigned short field_08;    /* 0x08 */
    unsigned short width;       /* 0x0A */
    unsigned short height;      /* 0x0C */
    unsigned char bufferWidth;  /* 0x0E */
    unsigned char format : 7;   /* 0x0F */
    unsigned char field_0F : 1;
} AgxTextureEntry;

typedef struct GsTex0 {
    unsigned long long tbp0 : 14;
    unsigned long long unk_14 : 23;
    unsigned long long cbp : 14;
    unsigned long long unk_51 : 13;
} GsTex0;

typedef struct GsMipTbp1 {
    unsigned long long tbp1 : 14;
    unsigned long long tbw1 : 6;
    unsigned long long tbp2 : 14;
    unsigned long long tbw2 : 6;
    unsigned long long tbp3 : 14;
    unsigned long long unk_54 : 10;
} GsMipTbp1;

typedef struct AgxTexture {
    unsigned long long q00;      /* 0x00 */
    GsTex0 tex0;                 /* 0x08 */
    unsigned long long q10;      /* 0x10 */
    GsMipTbp1 mipTbp1;           /* 0x18 */
    AgxTextureEntry entries[5];  /* 0x20 four mip levels, then the palette */
    unsigned short h70;          /* 0x70 */
    unsigned short h72;          /* 0x72 */
    unsigned char b74;           /* 0x74 */
    unsigned char b75;           /* 0x75 */
    unsigned char clutFormat;    /* 0x76 */
    unsigned char mipCount;      /* 0x77 */
} AgxTexture;

typedef struct PlatformGlobals {
    char pad_000[0x41C];
    AgxTexture *currentTexture;  /* 0x41C */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;

extern void sceVif1PkCnt(sceVif1Packet *packet, int flags);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void sceVif1PkRefLoadImage(sceVif1Packet *packet, unsigned short bp, unsigned char psm, unsigned short bw,
                                  void *data, unsigned int size, unsigned int x, unsigned int y,
                                  unsigned int width, unsigned int height);

void aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(sceVif1Packet *packet, AgxTexture *texture,
                                                                         unsigned int *vramAddr, unsigned int *clutAddr)
{
    unsigned int mipAddr[4];
    AgxTextureEntry *mip;
    AgxTextureEntry *clut;
    int count;
    int i;

    if (gplatformGlobals.currentTexture != texture) {
        gplatformGlobals.currentTexture = texture;
        mip = &texture->entries[0];
        clut = &texture->entries[4];

        sceVif1PkCnt(packet, 0);
        sceVif1PkAddCode(packet, 0);
        sceVif1PkAddCode(packet, 0x13000000);

        count = texture->mipCount;
        for (i = 0; i < count; i++) {
            sceVif1PkRefLoadImage(packet, *vramAddr >> 6, mip->format, mip->bufferWidth, mip->data, mip->quadwords,
                                  0, 0, mip->width, mip->height);
            mipAddr[i] = *vramAddr;
            *vramAddr += mip->vramSize * 4;
            mip++;
        }

        texture->tex0.tbp0 = mipAddr[0] >> 6;
        texture->tex0.cbp = *clutAddr >> 6;
        texture->mipTbp1.tbp1 = mipAddr[1] >> 6;
        texture->mipTbp1.tbp2 = mipAddr[2] >> 6;
        texture->mipTbp1.tbp3 = mipAddr[3] >> 6;

        if (texture->entries[4].data != 0) {
            sceVif1PkRefLoadImage(packet, *clutAddr >> 6, texture->clutFormat, 1, texture->entries[4].data,
                                  clut->quadwords, 0, 0, clut->width, clut->height);
            *clutAddr += 0x100;
        }
    }
}
