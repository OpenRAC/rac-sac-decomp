/* LOADER_FindTextureSet__FUiUi -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the texture of the given index in the texture set with the given hash, or
 * null when there is no such set or the index is not below 8.
 */

typedef struct LOADER_TextureSet {
    int unk_00;                         /* 0x00 */
    void *textures[8];                  /* 0x04 */
} LOADER_TextureSet;

typedef struct TextureSetNode {
    unsigned int key;                   /* 0x00 */
    LOADER_TextureSet *value;           /* 0x04 */
} TextureSetNode;

typedef struct TextureSetMap {
    char pad_00[0x10];
    TextureSetNode *items;              /* 0x10 */
    char pad_14[0x08];
    int cursor;                         /* 0x1C */
} TextureSetMap;

extern TextureSetMap s_pTextureSetMap;
extern int FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(TextureSetMap *self, const unsigned int *key, int *hint);

static __inline__ int Exists(TextureSetMap *self, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(self, key, &self->cursor);

    if (index < 0) {
        return 0;
    }
    self->cursor = index;
    return 1;
}

static __inline__ LOADER_TextureSet *Find(TextureSetMap *self, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(self, key, &self->cursor);

    if (index == -1) {
        return 0;
    }
    self->cursor = index;
    return self->items[index].value;
}

void *LOADER_FindTextureSet__FUiUi(unsigned int hash, unsigned int index)
{
    if (!(unsigned char)Exists(&s_pTextureSetMap, &hash) || index >= 8) {
        return 0;
    }
    return Find(&s_pTextureSetMap, &hash)->textures[index];
}
