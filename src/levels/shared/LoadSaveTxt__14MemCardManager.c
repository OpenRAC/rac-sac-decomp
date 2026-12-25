/* LoadSaveTxt__14MemCardManager -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the preview texture of each used save slot; a slot whose texture is already the right one
 * is left alone, and an old texture is released first.
 */

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    char pad_00[0xC];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[0x20];
    unsigned int hash;                      /* 0x30 */
} AglTexture;

typedef struct SaveData {
    char pad_000[0xECC];
    int level;                              /* 0xECC */
} SaveData;

typedef struct SaveSlot {
    unsigned char used;                     /* 0x00 */
    char pad_01[7];
    SaveData *data;                         /* 0x08 */
    AglTexture *texture;                    /* 0x0C */
} SaveSlot;

typedef struct MemCardManager {
    char pad_00[0x24];
    SaveSlot slots[4];                      /* 0x24 */
} MemCardManager;

extern unsigned int GetSaveLevelTextureNameHash__14MemCardManageri(int level);
extern const char *GetSaveLevelTextureName__14MemCardManageri(int level);
extern AglTexture *LoadFromFile__13AglTextureMgrPCcb(const char *name, int keep);

void LoadSaveTxt__14MemCardManager(MemCardManager *self)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (self->slots[i].used && self->slots[i].data) {
            if (self->slots[i].texture) {
                if (GetSaveLevelTextureNameHash__14MemCardManageri(self->slots[i].data->level) == self->slots[i].texture->hash) {
                    continue;
                }
                self->slots[i].texture->vtbl->release((char *)self->slots[i].texture + self->slots[i].texture->vtbl->relDelta);
                self->slots[i].texture = 0;
            }
            self->slots[i].texture = LoadFromFile__13AglTextureMgrPCcb(GetSaveLevelTextureName__14MemCardManageri(self->slots[i].data->level), 1);
        }
    }
}
