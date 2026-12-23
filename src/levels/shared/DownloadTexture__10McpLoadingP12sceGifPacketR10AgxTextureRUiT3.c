/* DownloadTexture__10McpLoadingP12sceGifPacketR10AgxTextureRUiT3 -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the upload of every mip level of a texture and of its palette, and
 * writes the video memory addresses they get into the texture's registers.
 */

typedef struct sceGifPacket sceGifPacket;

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

typedef struct GsMipTbp1 {
    unsigned long tbp1 : 14;
    unsigned long tbw1 : 6;
    unsigned long tbp2 : 14;
    unsigned long tbw2 : 6;
    unsigned long tbp3 : 14;
    unsigned long tbw3 : 6;
    unsigned long pad : 4;
} GsMipTbp1;

typedef struct AgxTextureEntry {
    const void *image;              /* 0x00 */
    unsigned short size;            /* 0x04 */
    unsigned short vramWords;       /* 0x06 */
    unsigned short unk_08;          /* 0x08 */
    unsigned short width;           /* 0x0A */
    unsigned short height;          /* 0x0C */
    unsigned char bufferWidth;      /* 0x0E */
    unsigned char format;           /* 0x0F */
} AgxTextureEntry;

typedef struct AgxTexture {
    unsigned long unk_00;           /* 0x00 */
    GsTex0 tex0;                    /* 0x08 */
    unsigned long unk_10;           /* 0x10 */
    GsMipTbp1 mipTbp1;              /* 0x18 */
    AgxTextureEntry levels[4];      /* 0x20 */
    AgxTextureEntry clut;           /* 0x60 */
    char pad_70[6];
    unsigned char clutFormat;       /* 0x76 */
    unsigned char levelCount;       /* 0x77 */
} AgxTexture;

typedef struct McpLoading McpLoading;

extern void sceGifPkRefLoadImage(sceGifPacket *packet, unsigned short dbp, unsigned char dpsm,
                                 unsigned short dbw, const void *image, unsigned int size,
                                 unsigned int dsax, unsigned int dsay, unsigned int width,
                                 unsigned int height);

void DownloadTexture__10McpLoadingP12sceGifPacketR10AgxTextureRUiT3(
    McpLoading *self, sceGifPacket *packet, AgxTexture *texture, unsigned int *vramAddress,
    unsigned int *clutAddress)
{
    unsigned int addresses[4];
    const AgxTextureEntry *entry = texture->levels;
    int count = texture->levelCount;
    int i;

    for (i = 0; i < count; i++) {
        sceGifPkRefLoadImage(packet, *vramAddress >> 6, entry->format & 0x7F, entry->bufferWidth,
                             entry->image, entry->size, 0, 0, entry->width, entry->height);
        addresses[i] = *vramAddress;
        *vramAddress += entry->vramWords * 4;
        entry++;
    }

    texture->tex0.tbp0 = addresses[0] >> 6;
    texture->tex0.cbp = *clutAddress >> 6;
    texture->mipTbp1.tbp1 = addresses[1] >> 6;
    texture->mipTbp1.tbp2 = addresses[2] >> 6;
    texture->mipTbp1.tbp3 = addresses[3] >> 6;

    entry = &texture->clut;
    if (entry->image != 0) {
        sceGifPkRefLoadImage(packet, *clutAddress >> 6, texture->clutFormat, 1, entry->image,
                             entry->size, 0, 0, entry->width, entry->height);
        *clutAddress += 0x100;
    }
}
