/* Dump__10AglTexturei -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints one line about the texture: size, two format values, memory use in
 * kilobytes and name.
 */

typedef struct AglTexture AglTexture;

typedef struct AglTextureVtbl {
    char pad_00[0x18];
    short getNameDelta;                 /* 0x18 */
    short getNameIndex;                 /* 0x1A */
    const char *(*getName)(const void *self);   /* 0x1C */
} AglTextureVtbl;

typedef struct AgxImage {
    void *data;                         /* 0x00 */
    unsigned short size;                /* 0x04, in units of 16 bytes */
    char pad_06[0x0A];
} AgxImage;

typedef struct AgxTexture {
    char pad_00[0x20];
    AgxImage images[5];                 /* 0x20 */
    char pad_70[4];
    unsigned char unk_74;               /* 0x74 */
    char pad_75[2];
    unsigned char unk_77;               /* 0x77 */
} AgxTexture;

struct AglTexture {
    char pad_00[0x0C];
    const AglTextureVtbl *vtbl;         /* 0x0C */
    char pad_10[0x24];
    unsigned short width;               /* 0x34 */
    unsigned short height;              /* 0x36 */
    AgxTexture texture;                 /* 0x38 */
};

extern const char D_FE_0012BB10[];
extern void Printf_NoIndent__6ApeLogPCce(const char *format, ...);

void Dump__10AglTexturei(AglTexture *self, int index)
{
    AgxTexture *texture = &self->texture;
    unsigned int levels = texture->unk_77;
    unsigned int format = texture->unk_74;
    unsigned int size = 0;
    unsigned int i;

    for (i = 0; i < 5; i++) {
        size += texture->images[i].size * 16;
    }
    Printf_NoIndent__6ApeLogPCce(D_FE_0012BB10, self->width, self->height, format, levels, size >> 10,
                                 self->vtbl->getName((char *)self + self->vtbl->getNameDelta));
}
