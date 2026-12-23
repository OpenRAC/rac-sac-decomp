/* Reset__14AglTextureBase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the texture and gives it the default filter and wrap modes, all marked as
 * changed.
 */

typedef struct AglTextureBase {
    char pad_00[0x10];
    char name[0x20];                        /* 0x10 */
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    char texture[0x78];                     /* 0x38 */
    int unk_B0;                             /* 0xB0 */
    int sortID;                             /* 0xB4 */
    unsigned short minFilter;               /* 0xB8 */
    unsigned short magFilter;               /* 0xBA */
    unsigned short mipFilter;               /* 0xBC */
    unsigned short wrapU;                   /* 0xBE */
    unsigned short wrapV;                   /* 0xC0 */
    unsigned short wrapW;                   /* 0xC2 */
    unsigned short changed;                 /* 0xC4 */
} AglTextureBase;

extern void *__as__10AgxTexturei(void *self, int value);

void Reset__14AglTextureBase(AglTextureBase *self)
{
    __as__10AgxTexturei(self->texture, 0);
    self->unk_B0 = 0;
    self->hash = 0;
    self->width = 0;
    self->height = 0;
    self->minFilter = 1;
    self->magFilter = 1;
    self->mipFilter = 1;
    self->wrapU = 1;
    self->wrapV = 1;
    self->name[0] = 0;
    self->wrapW = 1;
    self->changed = 7;
}
