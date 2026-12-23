/* LEVEL_LoadLevel__FPCc -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the sound banks of the current level's definition and of the definitions it
 * includes, then sets up collision, effects, drawing, actors and mobys, and loads
 * the sky files of the level archive.
 */

typedef struct WAD_HEADER WAD_HEADER;
typedef struct WAD_FILE_HEADER WAD_FILE_HEADER;

typedef struct ApeStringArray {
    const char **items;                 /* 0x00 */
    unsigned short count;               /* 0x04 */
    char pad_06[0xE];
} ApeStringArray;

typedef struct ApeHashArray {
    unsigned int *items;                /* 0x00 */
    unsigned short count;               /* 0x04 */
    char pad_06[0xE];
} ApeHashArray;

typedef struct ApeLevelDef {
    char pad_000[0x80];
    ApeHashArray includes;              /* 0x080 */
    char pad_094[0xB4];
    ApeStringArray soundBanks;          /* 0x148 */
    ApeStringArray soundGroups;         /* 0x15C */
} ApeLevelDef;

/* Sorted map from the hash of a name to a level definition, with the last index found. */
typedef struct LevelDefEntry {
    unsigned int key;                   /* 0x00 */
    ApeLevelDef *value;                 /* 0x04 */
} LevelDefEntry;

typedef struct LevelDefMap {
    char pad_00[0x10];
    LevelDefEntry *items;               /* 0x10 */
    int flags;                          /* 0x14 */
    int unk_18;                         /* 0x18 */
    int current;                        /* 0x1C */
} LevelDefMap;

extern LevelDefMap _11ApeLevelDef$s_levelDef;
extern int G_levelId;
extern const char *g_main_LevelName[];
extern WAD_HEADER *g_pLevelWadData;
extern unsigned char g_moby_firstInit;
extern unsigned int D_L01_0024D210;
extern unsigned int D_L01_0024D214;
extern unsigned char D_L01_0024D218;
extern unsigned int D_L01_0031AA90[8];
extern unsigned int D_L01_0031AAB0[8];

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern int SOUND_LoadBank__FPCcUi(const char *name, unsigned int group);
extern WAD_FILE_HEADER *LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(int type);
extern void LOADER_LoadCollisionMesh__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);
extern unsigned int LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(WAD_FILE_HEADER *asset, int sky);
extern int LOADER_LoadBOG__Fv(void);
extern WAD_FILE_HEADER *WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(int type, WAD_HEADER *header);
extern WAD_FILE_HEADER *WAD_NextAssetByType__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *asset);
extern void DRAW_ReserveMemory__FUiUiUi(unsigned int objects, unsigned int meshes, unsigned int vertices);
extern void PAR_ReserveMemory__Fi(int size);
extern void ACTOR_ReserveMemory__Fii(int count, int size);
extern void LWMODEL_ReserveMemory__FUi(unsigned int count);
extern void GLOBALVARS_SetLevelSeen__FUi(unsigned int level);
extern float func_L01_01E6D8(int level);
extern void DYNAGRID_Init__Ff(float size);
extern void PART_Init__Fv(void);
extern void DRAW_Init__Fv(void);
extern void PAR_Init__Fv(void);
extern void ACTOR_Init__Fv(void);
extern void LWMODEL_Init__Fv(void);
extern void CURSOR_Init__Fv(void);
extern void func_L01_01F758(void);
extern void ENEMYSTATS_InitOnce__Fv(void);
extern void MOBY_FixLinks__Fv(void);
extern void func_L01_0215E0(void);
extern void LWSHRAPNEL_Init__Fv(void);
extern void BREAKABLE_Init__Fv(void);
extern void LOADER_LoadNavMeshes__Fv(void);
extern void EffectsManager_PreMobyInitEffects__Fv(void);
extern void GlobalSound_Init__Fv(void);
extern void MOBY_InitMobys__Fv(void);
extern void LEVEL_InitEffects__Fv(void);
extern void CAMDRIVER_LoadLevel__Fv(void);
extern void func_L01_021610(void);

static __inline__ unsigned char SelectLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ ApeLevelDef *GetLevelDef(LevelDefMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

static __inline__ ApeLevelDef *FindLevelDef(const char *name)
{
    unsigned int key = GenerateHash32__7ApeHashPCc(name);

    if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, &key)) {
        return GetLevelDef(&_11ApeLevelDef$s_levelDef, &key);
    }
    return 0;
}

static __inline__ unsigned int Count(const ApeStringArray *self)
{
    return self->count;
}

static __inline__ const char **At(const ApeStringArray *self, unsigned char i)
{
    return &self->items[i];
}

static __inline__ ApeLevelDef *GetIncluded(const ApeHashArray *includes)
{
    if (includes->count != 0) {
        unsigned int key = includes->items[0];

        if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, &key)) {
            return GetLevelDef(&_11ApeLevelDef$s_levelDef, &key);
        }
    }
    return 0;
}

void LEVEL_LoadLevel__FPCc(const char *path)
{
    ApeLevelDef *def;
    WAD_FILE_HEADER *terrain;
    WAD_FILE_HEADER *asset;
    int count;

    def = FindLevelDef(g_main_LevelName[G_levelId]);
    while (def != 0) {
        unsigned int i;

        for (i = 0; i < Count(&def->soundBanks); i++) {
            const char *bank = *At(&def->soundBanks, i);

            SOUND_LoadBank__FPCcUi(bank, SIG_CalcCaseInsensitiveSignature__FPCc(*At(&def->soundGroups, i)));
        }
        def = GetIncluded(&def->includes);
    }
    D_L01_0024D214 = 0xFFFFFFFF;
    {
        unsigned int i;

        for (i = 0; i < 8; i++) {
            D_L01_0031AA90[i] = 0xFFFFFFFF;
        }
    }
    LOADER_LoadCollisionMesh__FP15WAD_FILE_HEADER(LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(2));
    PART_Init__Fv();
    DRAW_Init__Fv();
    DRAW_ReserveMemory__FUiUiUi(0x200, 0x40000, 0x10000);
    PAR_Init__Fv();
    PAR_ReserveMemory__Fi(0x40000);
    ACTOR_Init__Fv();
    ACTOR_ReserveMemory__Fii(0x40, 0x1000);
    LWMODEL_Init__Fv();
    LWMODEL_ReserveMemory__FUi(0x200);
    CURSOR_Init__Fv();
    GLOBALVARS_SetLevelSeen__FUi(G_levelId);
    if (LOADER_LoadBOG__Fv()) {
        func_L01_01F758();
        ENEMYSTATS_InitOnce__Fv();
        g_moby_firstInit = 1;
        MOBY_FixLinks__Fv();
        DYNAGRID_Init__Ff(func_L01_01E6D8(G_levelId));
        func_L01_0215E0();
        LWSHRAPNEL_Init__Fv();
        BREAKABLE_Init__Fv();
        LOADER_LoadNavMeshes__Fv();
        EffectsManager_PreMobyInitEffects__Fv();
        GlobalSound_Init__Fv();
        MOBY_InitMobys__Fv();
        LEVEL_InitEffects__Fv();
        g_moby_firstInit = 0;
    }
    terrain = LOADER_FindAssetsByType__F14WAD_ASSET_TYPE(0);
    if (terrain != 0) {
        D_L01_0024D210 = LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(terrain, 1);
    } else {
        D_L01_0024D210 = 0xFFFFFFFF;
    }
    count = 0;
    asset = WAD_FindAssetsByType__F14WAD_ASSET_TYPEP10WAD_HEADER(1, g_pLevelWadData);
    while (asset != 0) {
        D_L01_0031AAB0[count] = LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb(asset, 1);
        count++;
        asset = WAD_NextAssetByType__FP15WAD_FILE_HEADER(asset);
    }
    D_L01_0024D218 = count;
    CAMDRIVER_LoadLevel__Fv();
    func_L01_021610();
}
