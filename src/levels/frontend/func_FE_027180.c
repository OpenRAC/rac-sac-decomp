/* func_FE_027180 -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the sound globals of the module when the start-up code asks for it: two
 * small records, the null sound handle, and the maps of streams, settings and banks,
 * each of which is registered with the map manager.
 */

typedef struct ApeTBinMapBase {
    short field_00;                         /* 0x00 */
    short field_02;                         /* 0x02 */
    short field_04;                         /* 0x04 */
    int field_08;                           /* 0x08 */
    const void *vtable;                     /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    int field_18;                           /* 0x18 */
    int field_1C;                           /* 0x1C */
} ApeTBinMapBase;

typedef struct SOUND_ASSET_HANDLE {
    void *asset;                            /* 0x00 */
    unsigned int id;                        /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct AVec2 { float x, y; } AVec2;
typedef struct AVec4 { float x, y, z, w; } AVec4;

extern AVec4 D_FE_0013F9B8;
extern AVec2 D_FE_0013F9C8[2];
extern SOUND_ASSET_HANDLE G_nullSoundAssetHandle;
extern ApeTBinMapBase D_FE_0013F9E0;
extern ApeTBinMapBase fasndVOSigTable;
extern ApeTBinMapBase fasndOperaSigTable;
extern ApeTBinMapBase fasndLevelStreamSigTable;
extern ApeTBinMapBase g_soundConfigTable;
extern ApeTBinMapBase g_soundBankTable[128];
extern ApeTBinMapBase g_soundBankTableMap;
extern const char D_FE_0011B538[];
extern const char D_FE_0011B5A0[];
extern const char D_FE_0011B600[];
extern const char D_FE_0011B660[];

extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *base);

static __inline__ void Set2(AVec2 *self, float x, float y)
{
    self->x = x;
    self->y = y;
}

static __inline__ void Set4(AVec4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void InitHandle(SOUND_ASSET_HANDLE *self)
{
    self->asset = 0;
    self->id = 0xFFFFFFFF;
}

static __inline__ void InitMap(ApeTBinMapBase *self, const void *vtable)
{
    self->field_00 = 0;
    self->field_02 = 0;
    self->field_04 = 8;
    self->field_08 = 0;
    self->field_10 = 0;
    self->field_14 &= ~1;
    self->field_18 = 0;
    self->vtable = vtable;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(self);
    self->field_1C = 0;
}

static __inline__ void InitSigMap(ApeTBinMapBase *self)
{
    InitMap(self, D_FE_0011B5A0);
}

static __inline__ void InitSigMapArray(ApeTBinMapBase *map, int last)
{
    for (; last != -1; last--) {
        InitSigMap(map);
        map++;
    }
}

void func_FE_027180(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        AVec2 *pair = D_FE_0013F9C8;

        Set4(&D_FE_0013F9B8, 0.0f, 0.0f, 0.0f, 1.0f);
        Set2(pair, 0.0f, 0.0f);
        pair++;
        Set2(pair, 0.15f, 0.15f);
        InitHandle(&G_nullSoundAssetHandle);
        InitMap(&D_FE_0013F9E0, D_FE_0011B538);
        InitSigMap(&fasndVOSigTable);
        InitSigMap(&fasndOperaSigTable);
        InitSigMap(&fasndLevelStreamSigTable);
        InitMap(&g_soundConfigTable, D_FE_0011B600);
        InitSigMapArray(g_soundBankTable, 127);
        InitMap(&g_soundBankTableMap, D_FE_0011B660);
    }
}
