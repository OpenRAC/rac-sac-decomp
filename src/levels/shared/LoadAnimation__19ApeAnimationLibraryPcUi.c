/* LoadAnimation__19ApeAnimationLibraryPcUi -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads an animation file into this library and returns the motion with the given
 * hash, or null when the file or the motion is missing. The results of opening,
 * processing and closing the reader are dropped, and the motion is looked up twice, once
 * to test for it and once to get it.
 */

typedef struct ApeAnimDef ApeAnimDef;

typedef struct {
    unsigned int key;               /* 0x00 */
    ApeAnimDef *value;          /* 0x04 */
} MapEntry;

typedef struct {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    MapEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} BinMap;

typedef struct {
    unsigned int hash;              /* 0x00 */
    BinMap motions;                 /* 0x04 */
} ApeAnimationLibrary;

typedef struct {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;
    void (*close)(void *self);
} FileVtable;

typedef struct {
    char pad_00[0x110];
    const FileVtable *vtable;       /* 0x110 */
} ApeFile;

typedef struct {
    int field_00[4];                /* 0x00 */
} CReader;

extern unsigned int _19ApeAnimationLibrary$m_animLibrary;
extern char D_FE_0012E2F8[];
extern char D_FE_0012E288[];
extern CReader *__Q23IFF7CReader(CReader *self);
extern void _$_Q23IFF7CReader(CReader *self, int flags);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern int Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(CReader *self, ApeFile *file, int flags);
extern int Process__Q23IFF7CReaderPv(CReader *self, void *object);
extern int Close__Q23IFF7CReader(CReader *self);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(BinMap *self, const unsigned int *key, int *index);

static __inline__ unsigned char Contains(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->cursor);

    if (index < 0)
        return 0;
    map->cursor = index;
    return 1;
}

static __inline__ ApeAnimDef *Get(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP10ApeAnimDefRCUiRi(map, key, &map->cursor);

    if (index == -1)
        return 0;
    map->cursor = index;
    return map->items[index].value;
}

static __inline__ ApeAnimDef *FindMotion(ApeAnimationLibrary *library, unsigned int hash)
{
    if (Contains(&library->motions, &hash))
        return Get(&library->motions, &hash);
    return 0;
}

ApeAnimDef *LoadAnimation__19ApeAnimationLibraryPcUi(ApeAnimationLibrary *self, char *name, unsigned int hash)
{
    CReader reader;
    ApeFile *file;
    ApeAnimDef *motion;

    _19ApeAnimationLibrary$m_animLibrary = self->hash;
    __Q23IFF7CReader(&reader);
    file = Open__7ApeFilePCcT1(name, D_FE_0012E2F8);
    if (file == 0) {
        _$_Q23IFF7CReader(&reader, 2);
        return 0;
    }
    Open__Q23IFF7CReaderP7ApeFileQ33IFF7CReader5Flags(&reader, file, 0);
    Process__Q23IFF7CReaderPv(&reader, 0);
    Close__Q23IFF7CReader(&reader);
    file->vtable->close((char *)file + file->vtable->delta);
    _19ApeAnimationLibrary$m_animLibrary = GenerateHash32__7ApeHashPCc(D_FE_0012E288);
    motion = FindMotion(self, hash);
    _$_Q23IFF7CReader(&reader, 2);
    return motion;
}
