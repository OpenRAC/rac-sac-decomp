/* _$_11ApeLevelDef -- 1008 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a level definition: resets the two fog slots, frees every string
 * held by the file lists, deletes the owned map objects and releases the
 * arrays themselves.
 */

typedef struct ApeRGBA {
    unsigned char c[4];
} ApeRGBA;

typedef struct ApeArrayBase {
    void **items;                   /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    char pad_08[0xC];
} ApeArrayBase;

typedef struct BinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    void *data;                     /* 0x10 */
} BinMap;

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    void *value;                    /* 0x04 */
} MapEntry;

/* An object of the last list; it owns a map. */
typedef struct LevelMapObject {
    char pad_00[0x6C];
    BinMap map;                     /* 0x6C */
} LevelMapObject;

typedef struct ApeLevelDef {
    char pad_00[0x80];
    ApeArrayBase array_80;          /* 0x80 */
    ApeArrayBase atmospherics;      /* 0x94 */
    ApeArrayBase sceneFiles;        /* 0xA8 */
    ApeArrayBase directorFiles;     /* 0xBC */
    ApeArrayBase array_D0;          /* 0xD0 */
    ApeArrayBase array_E4;          /* 0xE4 */
    ApeArrayBase knowledgeScripts;  /* 0xF8 */
    ApeArrayBase settingFiles;      /* 0x10C */
    ApeArrayBase preCacheFiles;     /* 0x120 */
    ApeArrayBase guiFiles;          /* 0x134 */
    ApeArrayBase array_148;         /* 0x148 */
    ApeArrayBase array_15C;         /* 0x15C */
    char pad_170[0x70];
    unsigned char fogSet;           /* 0x1E0 */
    unsigned char fogFlags[3];      /* 0x1E1 */
    float fogValues[4];             /* 0x1E4 */
    ApeRGBA fogColours[2];          /* 0x1F4 */
    int fogInts[4];                 /* 0x1FC */
    char pad_20C[0x54];
    ApeArrayBase mapObjects;        /* 0x260 */
} ApeLevelDef;

extern void SetARGB__7ApeRGBAUi(ApeRGBA *self, unsigned int argb);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);
extern void BucketFree__6ApeMemPvUi(void *ptr, unsigned int size);
extern void Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(BinMap *map);
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);

static __inline__ unsigned int Count(const ApeArrayBase *array)
{
    return array->count;
}

static __inline__ void **At(const ApeArrayBase *array, unsigned int i)
{
    return &array->items[i];
}

/* Releases one heap string. */
static __inline__ void FreeString(void *string)
{
    _Free__6ApeMemPv10ApeMemPool(string, 0);
}

static __inline__ void DestroyMap(BinMap *map)
{
    unsigned int size = map->capacity * sizeof(MapEntry);

    if (map->data != 0) {
        BucketFree__6ApeMemPvUi(map->data, size);
        map->data = 0;
    }
    Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

static __inline__ void DeleteMapObject(LevelMapObject *object)
{
    if (object != 0) {
        DestroyMap(&object->map);
        _Free__6ApeMemPv10ApeMemPool(object, 0);
    }
}

void _$_11ApeLevelDef(ApeLevelDef *self, int flags)
{
    unsigned int i;
    unsigned int file;
    unsigned int pair;
    unsigned int object;

    for (i = 0; i < 2; i++) {
        ApeRGBA colour;

        self->fogFlags[i] = 0;
        self->fogValues[i] = 0.0f;
        self->fogValues[i + 2] = 0.0f;
        SetARGB__7ApeRGBAUi(&colour, 0);
        self->fogColours[i] = colour;
        self->fogInts[i] = 0;
    }
    for (file = 0; file < Count(&self->sceneFiles); file++) {
        FreeString(*At(&self->sceneFiles, file));
    }
    for (file = 0; file < Count(&self->directorFiles); file++) {
        FreeString(*At(&self->directorFiles, file));
    }
    for (file = 0; file < Count(&self->array_D0); file++) {
        FreeString(*At(&self->array_D0, file));
    }
    for (file = 0; file < Count(&self->knowledgeScripts); file++) {
        FreeString(*At(&self->knowledgeScripts, file));
    }
    for (file = 0; file < Count(&self->settingFiles); file++) {
        FreeString(*At(&self->settingFiles, file));
    }
    for (file = 0; file < Count(&self->preCacheFiles); file++) {
        FreeString(*At(&self->preCacheFiles, file));
    }
    for (file = 0; file < Count(&self->guiFiles); file++) {
        FreeString(*At(&self->guiFiles, file));
    }
    for (pair = 0; pair < Count(&self->array_148); pair++) {
        FreeString(*At(&self->array_148, pair));
        FreeString(*At(&self->array_15C, pair));
    }
    for (object = 0; object < Count(&self->mapObjects); object++) {
        DeleteMapObject(*At(&self->mapObjects, object));
    }
    Destroy__12ApeArrayBase(&self->mapObjects);
    Destroy__12ApeArrayBase(&self->array_15C);
    Destroy__12ApeArrayBase(&self->array_148);
    Destroy__12ApeArrayBase(&self->guiFiles);
    Destroy__12ApeArrayBase(&self->preCacheFiles);
    Destroy__12ApeArrayBase(&self->settingFiles);
    Destroy__12ApeArrayBase(&self->knowledgeScripts);
    Destroy__12ApeArrayBase(&self->array_E4);
    Destroy__12ApeArrayBase(&self->array_D0);
    Destroy__12ApeArrayBase(&self->directorFiles);
    Destroy__12ApeArrayBase(&self->sceneFiles);
    Destroy__12ApeArrayBase(&self->atmospherics);
    Destroy__12ApeArrayBase(&self->array_80);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
