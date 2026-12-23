/* RENDEREFFECT_SetSuperBloom__Fb -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the exaggerated bloom of the main render target on, or puts back the
 * bloom settings from the definition of the current level.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { unsigned char c[4]; } ApeRGBA;

typedef union AVec3 {
    float f[4];
    u128 q;
} AVec3;

typedef struct BloomSettings {
    unsigned char enabled;                  /* 0x00 */
    char pad_01[0x1F];
    AVec3 colour;                           /* 0x20 */
    float strength;                         /* 0x30 */
} BloomSettings;

typedef struct AglRenderTargetBase {
    char pad_00[0xF8];
    BloomSettings **bloom;                  /* 0xF8 */
} AglRenderTargetBase;

typedef struct McpGlobals {
    char pad_00[0x1C094];
    AglRenderTargetBase *mainTarget;        /* 0x1C094 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

typedef struct ApeLevelDef {
    char pad_00[0x204];
    unsigned char bloomEnabled;             /* 0x204 */
    unsigned char bloomFlag;                /* 0x205 */
    char pad_206[2];
    float bloomStrength;                    /* 0x208 */
    ApeRGBA bloomColour;                    /* 0x20C */
} ApeLevelDef;

typedef struct LevelDefEntry {
    unsigned int key;                       /* 0x00 */
    ApeLevelDef *value;                     /* 0x04 */
} LevelDefEntry;

/* Sorted map from the hash of a name to a level definition, with the last index found. */
typedef struct LevelDefMap {
    char pad_00[0x10];
    LevelDefEntry *items;                   /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} LevelDefMap;

extern McpGlobalsRef g_pMcpGlobals;
extern int G_levelId;
extern const char *g_main_LevelName[];
extern LevelDefMap _11ApeLevelDef$s_levelDef;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);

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

static __inline__ void SetColour(AVec3 *to, float r, float g, float b)
{
    AVec3 colour;

    colour.f[0] = r;
    colour.f[1] = g;
    colour.f[2] = b;
    to->q = colour.q;
}

static __inline__ void SetColourRGBA(AVec3 *to, ApeRGBA colour)
{
    to->f[0] = colour.c[0];
    to->f[1] = colour.c[1];
    to->f[2] = colour.c[2];
}

void RENDEREFFECT_SetSuperBloom__Fb(int enabled)
{
    BloomSettings *bloom = *g_pMcpGlobals.instance->mainTarget->bloom;

    if (enabled) {
        bloom->enabled = 1;
        bloom->strength = 11.0f;
        SetColour(&bloom->colour, 15.0f, 15.0f, 15.0f);
    } else {
        ApeLevelDef *def = FindLevelDef(g_main_LevelName[G_levelId]);

        if (def->bloomEnabled) {
            bloom->enabled = def->bloomFlag;
            bloom->strength = def->bloomStrength;
            SetColourRGBA(&bloom->colour, def->bloomColour);
        } else {
            bloom->enabled = 0;
        }
    }
}
