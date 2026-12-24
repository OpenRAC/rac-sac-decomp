/* Level08Fan_CheckForBlossom__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for an open blossom inside the fan's trigger. The first one found stops
 * the fan, which is then overgrown. Returns whether that happened.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;
typedef struct TangleGrowthConfig TangleGrowthConfig;
typedef struct MATRIX4 MATRIX4;

typedef struct FanParams {
    char pad_00[0x10];
    Trigger *trigger;               /* 0x10 */
} FanParams;

/* The object starts with its matrix; the position is the last row. */
typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    FanParams *params;              /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[0xA];
} Moby;

extern Moby *D_L22_0027D06C;
extern Moby *D_L22_0027D070;
extern TangleGrowthConfig g_pLvl08Fan_tangleEffectConf;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void Level08Fan_Stop__FP4Moby(Moby *fan);
extern void TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(MATRIX4 *matrix, const TangleGrowthConfig *config);

int Level08Fan_CheckForBlossom__FP4Moby(Moby *self)
{
    FanParams *params = self->params;
    Moby *blossom;

    for (blossom = D_L22_0027D06C; blossom != D_L22_0027D070; blossom++) {
        if (blossom->flags & 1) {
            int anim = MOBY_GetMobyAnim__FPC4Moby(blossom);

            if ((anim == 1 || anim == 2) && params->trigger != 0
                && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &blossom->pos)) {
                Level08Fan_Stop__FP4Moby(self);
                self->drawFlags = 0;
                TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig((MATRIX4 *)self, &g_pLvl08Fan_tangleEffectConf);
                return 1;
            }
        }
    }
    return 0;
}
