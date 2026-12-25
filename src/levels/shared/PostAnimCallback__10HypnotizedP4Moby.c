/* PostAnimCallback__10HypnotizedP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the ring of stars over a hypnotized moby and, one frame in ten, a spark
 * on one of its bones.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct HypnotizedConfig {
    unsigned int starBone;          /* 0x00 */
    unsigned int starSpread;        /* 0x04 */
    unsigned int anim;              /* 0x08 */
    float animSpeed;                /* 0x0C */
} HypnotizedConfig;

typedef struct HypnotizedData {
    char pad_00[4];
    unsigned int phase;             /* 0x04 */
    float time;                     /* 0x08 */
} HypnotizedData;

typedef struct StateContext {
    char pad_00[0xC];
    HypnotizedData *data;           /* 0x0C */
} StateContext;

typedef struct Hypnotized {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const HypnotizedConfig *config; /* 0x0C */
} Hypnotized;

struct Moby;

extern int rand(void);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const struct Moby *moby, MATRIX4 *out, unsigned int bone, int a, int b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const struct Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern int MOBY_GetBoneCount__FPC4Moby(const struct Moby *moby);
extern void MoneyClipLure_DrawStarEffect__FP4MobyPC7MATRIX4ff(struct Moby *moby, const MATRIX4 *matrix, float spread, float phase);
extern void MoneyClipLure_DrawSparkEffect__FP4MobyPC4VEC3(struct Moby *moby, const VEC3 *pos);

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandomBetween(int low, int high)
{
    return low + RandomBelow(high - low);
}

void PostAnimCallback__10HypnotizedP4Moby(Hypnotized *self, struct Moby *moby)
{
    HypnotizedData *data = self->context->data;

    if (data->phase == 0) {
        MATRIX4 matrix;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &matrix, self->config->starBone, 1, 0);
        MoneyClipLure_DrawStarEffect__FP4MobyPC7MATRIX4ff(moby, &matrix, self->config->starSpread, data->time);
        if (rand() * (1.0f / 2147483648.0f) <= 0.1f) {
            VEC3 pos;
            int bone = RandomBetween(1, MOBY_GetBoneCount__FPC4Moby(moby) - 1);

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, bone, 1, 0);
            MoneyClipLure_DrawSparkEffect__FP4MobyPC4VEC3(moby, &pos);
        }
    }
}
