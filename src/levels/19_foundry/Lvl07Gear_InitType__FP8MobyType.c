/* Lvl07Gear_InitType__FP8MobyType -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the range of mobys of a related type, loads the gear's four sounds and
 * works out the count and the cap share of its two tangle effects from their size.
 */

struct SOUND_ASSET_HANDLE;

typedef struct GearMoby {
    char pad_00[0x80];
} GearMoby;

typedef struct MobyType {
    char pad_00[0xC];
    GearMoby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct MobyPointer {
    GearMoby *moby;                 /* 0x00 */
} MobyPointer;

typedef struct TangleGrowthConfig {
    int field_00; /* 0x00 */
    int shape; /* 0x04 */
    float radius; /* 0x08 */
    float height; /* 0x0C */
    float density; /* 0x10 */
    float field_14; /* 0x14 */
    float count; /* 0x18 */
    float capShare; /* 0x1C */
} TangleGrowthConfig;

extern MobyPointer D_L19_00278730;
extern MobyPointer D_L19_00278734;
extern struct SOUND_ASSET_HANDLE D_L19_003BF060;
extern const unsigned int D_L19_002BB678[];
extern TangleGrowthConfig g_pLvl07Gear_tangleEffectConf;
extern TangleGrowthConfig D_L19_00278758;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void InitGrowth(TangleGrowthConfig *config)
{
    float area = 0.0f;

    switch (config->shape) {
    case 0:
        area = config->radius * 12.566371f * config->radius;
        config->capShare = 1.0f;
        break;
    case 1: {
        float cap = config->radius * 3.14159274f * config->radius;

        area = cap + config->radius * 6.28318548f * config->height;
        config->capShare = cap / area;
        break;
    }
    }
    config->count = area * config->density;
    config->capShare = config->capShare * config->field_14;
}

void Lvl07Gear_InitType__FP8MobyType(MobyType *type)
{
    MobyType *other = MOBY_GetType__FUi(0xC0078B95);

    D_L19_00278730.moby = other->mobys;
    D_L19_00278734.moby = other->mobys + other->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BF060, 0x6DBE0EA3, D_L19_002BB678, 4);
    InitGrowth(&g_pLvl07Gear_tangleEffectConf);
    InitGrowth(&D_L19_00278758);
}
