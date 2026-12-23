/* LoadPs2IFFCB__10AglTextureRQ23IFF7CReaderPv -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the graphics part of a texture from a file chunk and turns the stored image
 * offsets into pointers into the cooked buffer that is being loaded.
 */

typedef struct AgxImage {
    void *data;                         /* 0x00 */
    char pad_04[8];
    unsigned int unk_0C : 31;           /* 0x0C */
    unsigned int loaded : 1;
} AgxImage;

typedef struct AgxTexture {
    char pad_00[0x20];
    AgxImage images[5];                 /* 0x20 */
    char pad_70[8];
} AgxTexture;

typedef struct AglTexture {
    char pad_00[0x38];
    AgxTexture texture;                 /* 0x38 */
} AglTexture;

typedef struct ApeCookedLoading {
    char pad_00[0x20];
    unsigned int base;                  /* 0x20 */
} ApeCookedLoading;

struct CReader;

extern ApeCookedLoading *_16ApeCookedBuffers$s_pCurrentLoading;

extern AglTexture *ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern unsigned int Read__Q23IFF7CReaderPvUi(struct CReader *self, void *data, unsigned int size);
extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

static __inline__ AgxTexture *GetAgxTexture(AglTexture *self)
{
    return &self->texture;
}

int LoadPs2IFFCB__10AglTextureRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    AgxTexture *texture = GetAgxTexture(ApeBaseObjCast__H1Z10AglTexture_Pv15ApeEBaseObjType_PX01(object, 1));
    unsigned int base;
    unsigned int i;

    Read__Q23IFF7CReaderPvUi(reader, texture, sizeof(AgxTexture));
    base = _16ApeCookedBuffers$s_pCurrentLoading->base;
    for (i = 0; i < 5; i++) {
        void *data = 0;

        if (texture->images[i].data != (void *)0xFFFFFFFF) {
            data = ApePtrAdd__H1Zv_PX01Ui_PX01(texture->images[i].data, base);
        }
        texture->images[i].data = data;
        texture->images[i].loaded = 1;
    }
    return 1;
}
