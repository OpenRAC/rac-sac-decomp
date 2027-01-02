/* VehicleMine_Update__FP4Mobyf -- 332 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets a dropped mine fall until it lands, then makes it explode when it touches
 * something dangerous, hurts somebody or runs out of time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int pad_0C;
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct VehicleMineState {
    float speed;                            /* 0x00 */
} VehicleMineState;

typedef struct MobySub {
    char pad_00[0x10];
    float unk_10;                           /* 0x10 */
} MobySub;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[2];
    MobySub *sub;                           /* 0x48 */
    char pad_4C[0xC];
    VehicleMineState *state;                /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct FloatVar {
    float value;
} FloatVar;

typedef struct LevelIdVar {
    int value;
} LevelIdVar;

extern FloatVar D_L08_0024E844;
extern LevelIdVar G_levelId;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float height, int mask, int flags);
extern int VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo(Moby *self, CollSurfaceInfo *info);
extern int VehicleMine_DealDamage__FP4Moby(Moby *self);
extern void VehicleMine_Explode__FP4Moby(Moby *self);

void VehicleMine_Update__FP4Mobyf(Moby *self, float dt)
{
    if (self->mode == 0) {
        VehicleMineState *state = self->state;
        const VEC3 *pos = &self->pos;
        CollSurfaceInfo info;
        float distance;
        unsigned char hit;

        state->speed -= 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, pos, pos->y - D_L08_0024E844.value, 0x38, 0);
        if (hit && distance <= -state->speed) {
            self->mode = 1;
            self->pos.y -= distance;
            if (G_levelId.value == 8)
                self->sub->unk_10 = 1.0f;
            if (VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo(self, &info)) {
                VehicleMine_DealDamage__FP4Moby(self);
                VehicleMine_Explode__FP4Moby(self);
                return;
            }
        } else {
            self->pos.y += state->speed;
        }
    }
    if (VehicleMine_DealDamage__FP4Moby(self)) {
        VehicleMine_Explode__FP4Moby(self);
        return;
    }
    self->timer -= 1.0f;
    if (self->timer <= 0.0f)
        VehicleMine_Explode__FP4Moby(self);
}
