/* LoadANIBIFFCB__FRQ23IFF7CReaderPv -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the animation block of a library, turns its offsets into pointers and hands each
 * animation to the definition of the same number in the library.
 */

typedef struct CReader CReader;

typedef struct ApeAnimData {
    char pad_00[8];
    char *tracks;                   /* 0x08 */
    char pad_0C[0x29];
    unsigned char hasTracks;        /* 0x35 */
    char pad_36[0xA];
} ApeAnimData;

typedef struct ApeAnimDef {
    ApeAnimData *data;              /* 0x00 */
} ApeAnimDef;

typedef struct AnimBlock {
    ApeAnimData *anims;             /* 0x00 */
    char pad_04[4];
    unsigned char count;            /* 0x08 */
} AnimBlock;

/* Sorted map from number to definition, with the last probed index. */
typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimDef *value;              /* 0x04 */
} MapEntry;

typedef struct HashMap {
    char pad_00[0x10];
    MapEntry *items;                /* 0x10 */
    int flags;                      /* 0x14 */
    int unk_18;                     /* 0x18 */
    int current;                    /* 0x1C */
} HashMap;

typedef struct AnimLibrary {
    int unk_00;                     /* 0x00 */
    HashMap anims;                  /* 0x04 */
    AnimBlock *block;               /* 0x24 */
    unsigned int blockSize;         /* 0x28 */
} AnimLibrary;

extern unsigned int _19ApeAnimationLibrary$m_animLibrary;
extern AnimLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash);
extern unsigned int GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *self);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern unsigned int Read__Q23IFF7CReaderPvUi(CReader *self, void *data, unsigned int size);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(HashMap *map, const unsigned int *key,
                                                            int *index);

static __inline__ unsigned char SelectAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);

    if (index < 0)
        return 0;
    map->current = index;
    return 1;
}

static __inline__ ApeAnimDef *FindAnim(HashMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->current);
    ApeAnimDef *entry;

    if (index == -1) {
        entry = 0;
    } else {
        map->current = index;
        entry = map->items[index].value;
    }
    return entry;
}

static __inline__ ApeAnimDef *GetAnim(AnimLibrary *library, unsigned int id)
{
    if (!SelectAnim(&library->anims, &id))
        return 0;
    return FindAnim(&library->anims, &id);
}

int LoadANIBIFFCB__FRQ23IFF7CReaderPv(CReader *reader, void *context)
{
    AnimLibrary *library =
        GetAnimationLibrary__19ApeAnimationLibraryUi(_19ApeAnimationLibrary$m_animLibrary);
    unsigned int size = GetBytesLeftInChunk__CQ23IFF7CReader(reader);
    AnimBlock *block = BucketAlloc__6ApeMemUi(size);
    ApeAnimData *anims;
    unsigned int offset;
    char *address;
    int count;
    int i;

    library->block = block;
    library->blockSize = size;
    Read__Q23IFF7CReaderPvUi(reader, block, size);
    count = block->count;
    offset = (unsigned int)block->anims;
    address = (char *)block + offset;
    block->anims = (ApeAnimData *)address;
    anims = block->anims;
    for (i = 0; i < count; i++) {
        ApeAnimData *data = &anims[i];
        ApeAnimDef *def;

        offset = (unsigned int)data->tracks;
        address = (char *)block + offset;
        data->tracks = address;
        if (data->hasTracks && data->tracks == 0)
            data->hasTracks = 0;
        def = GetAnim(library, i);
        if (def != 0)
            def->data = data;
    }
    return 1;
}
