/* FlameEngine_Update__FP4Mobyf -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the two flame pillars of the engine through their cycle: burning,
 * shrinking, waiting and growing back. Damage and drawing follow the flames,
 * and a stopped engine does nothing.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct Trigger Trigger;

enum {
    FLAME_BURNING,
    FLAME_SHRINKING,
    FLAME_WAITING,
    FLAME_GROWING
};

typedef struct {
    float burnTime;              /* 0x00 */
    float waitTime;              /* 0x04 */
    float changeTime;            /* 0x08 */
    char pad_0C[8];
    Trigger *trigger;            /* 0x14 */
} FlameEngineParams;

typedef struct {
    char pad_00[0x14];
    float radiusStep;            /* 0x14 */
    float heightStep;            /* 0x18 */
    char pad_1C[0x18];
    float radius0;               /* 0x34 */
    float height0;               /* 0x38 */
    char pad_3C[0x30];
    float radius1;               /* 0x6C */
    float height1;               /* 0x70 */
    char pad_74[0x18];
    unsigned char stopped;       /* 0x8C */
    char pad_8D[3];
    unsigned int sound0;         /* 0x90 */
    unsigned int sound1;         /* 0x94 */
} FlameEngineState;

typedef struct {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[6];
    unsigned char phase;         /* 0x46 */
    char pad_47[0xD];
    FlameEngineParams *params;   /* 0x54 */
    FlameEngineState *state;     /* 0x58 */
    char pad_5C[0x14];
    float timer;                 /* 0x70 */
} Moby;

extern const VEC3 D_L22_002BA768;
extern const VEC3 D_L22_002BA778;
extern const SOUND_ASSET_HANDLE D_L22_003BEE20;

extern void FlameEngine_CheckForBlossom__FP4Moby(Moby *self);
extern void FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern void FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(Moby *self, const VEC3 *pos);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void FlameEngine_Update__FP4Mobyf(Moby *self, float dt)
{
    FlameEngineState *state = self->state;
    FlameEngineParams *params = self->params;
    VEC3 pos0;
    VEC3 pos1;

    if (state->stopped) {
        return;
    }

    FlameEngine_CheckForBlossom__FP4Moby(self);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos0, &self->matrix, &D_L22_002BA768);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos1, &self->matrix, &D_L22_002BA778);
    self->timer -= dt;

    switch (self->phase) {
    case FLAME_BURNING:
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos1);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos1);
        if (self->timer <= 0.0f || GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->timer = params->changeTime;
            self->phase = FLAME_SHRINKING;
        }
        break;

    case FLAME_SHRINKING:
        state->radius0 -= state->radiusStep;
        state->radius1 -= state->radiusStep;
        state->height0 -= state->heightStep;
        state->height1 -= state->heightStep;
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos1);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos1);
        if (self->timer <= 0.0f) {
            self->timer = params->waitTime;
            self->phase = FLAME_WAITING;
            SOUND_StopPositionalSound__FUib(state->sound0, 1);
            SOUND_StopPositionalSound__FUib(state->sound1, 1);
        }
        break;

    case FLAME_WAITING:
        if (self->timer <= 0.0f && !GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->timer = params->changeTime;
            self->phase = FLAME_GROWING;
            state->sound0 = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L22_003BEE20, &pos0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            state->sound1 = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L22_003BEE20, &pos1, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        break;

    case FLAME_GROWING:
        state->radius0 += state->radiusStep;
        state->radius1 += state->radiusStep;
        state->height0 += state->heightStep;
        state->height1 += state->heightStep;
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_CheckFlameDamage__FP4MobyPC4VEC3(self, &pos1);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos0);
        FlameEngine_DrawFlamePillar__FP4MobyPC4VEC3(self, &pos1);
        if (self->timer <= 0.0f) {
            self->timer = params->burnTime;
            self->phase = FLAME_BURNING;
        }
        break;
    }
}
