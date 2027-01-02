/* GadgetBot_UpdateElectricity__FP4Moby -- 340 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the electrified look of a gadget bot: the color flickers and lightning is spawned
 * at short intervals until the time is up.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct LightningTreeConfig {
    char pad_00[0x38];
    VEC3 pos;                       /* 0x38 */
} LightningTreeConfig;

typedef struct GadgetBotData {
    char pad_000[0x1E0];
    VEC3 center;                    /* 0x1E0 */
    char pad_1EC[0x38];
    float electricTime;             /* 0x224 */
    float lightningDelay;           /* 0x228 */
    int isElectrified;              /* 0x22C */
    LightningTreeConfig lightning;  /* 0x230 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotData *data;            /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

extern int rand(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(Moby *moby, const LightningTreeConfig *config);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ float RandomRange(float min, float max)
{
    return rand() * (1.0f / 2147483648.0f) * (max - min) + min;
}

void GadgetBot_UpdateElectricity__FP4Moby(Moby *self)
{
    GadgetBotData *data = self->data;

    CopyVec3(&data->lightning.pos, &data->center);
    if (data->isElectrified == 0) {
        self->flags &= ~0x80;
        return;
    }
    self->flags |= 0x80;
    self->color = MU_LerpColor__FUiUif(0xFFFFFFFF, 0xFFFF9999, RandomRange(0.0f, 1.0f));
    data->electricTime -= 1.0f / 25.0f;
    if (data->electricTime <= 0.0f) {
        data->isElectrified = 0;
        return;
    }
    data->lightningDelay -= 1.0f / 25.0f;
    if (data->lightningDelay <= 0.0f) {
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &data->lightning);
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &data->lightning);
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &data->lightning);
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &data->lightning);
        LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(self, &data->lightning);
        data->lightningDelay = 0.1f;
    }
}
