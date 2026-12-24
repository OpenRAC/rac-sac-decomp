/* CLANK_UpdateTargets__FP6PLAYER -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the target Clank aims at and points the camera driver at him: facing,
 * position, stick input, drift and strafing. The retail code also clears the
 * target position first, although it is always written before it is read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                           /* 0x10 */
    char pad_1C[0x30];
    void *object;                           /* 0x4C */
} Moby;

typedef struct State {
    int unk_00;                             /* 0x00 */
} State;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 facing;                            /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x60];
    float stickX;                           /* 0x09C */
    float stickY;                           /* 0x0A0 */
    char pad_0A4[0x1BC];
    Moby *moby;                             /* 0x260 */
    unsigned int flags;                     /* 0x264: 0x10 own camera, 0x100000 strafing */
    char pad_268[0x4F4];
    float targetDistance;                   /* 0x75C */
    VEC3 frameMotion;                       /* 0x760 */
    float drift;                            /* 0x76C */
    char pad_770[0x348];
    State *state;                           /* 0xAB8 */
    char pad_ABC[0x13C];
    State stateMove;                        /* 0xBF8 */
} PLAYER;

extern void PLAYER_SetTarget__FP6PLAYERf(PLAYER *player, float height);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, void *object);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(const VEC3 *motion);
extern void CAMDRIVER_SetDriftAzimuthScale__Ff(float scale);
extern void CAMDRIVER_SetStrafing__Fb(int strafing);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

void CLANK_UpdateTargets__FP6PLAYER(PLAYER *self)
{
    if (self->moby != 0) {
        VEC3 target = {0.0f, 0.0f, 0.0f};
        float x = self->stickX;
        float y = self->stickY;

        if (self->state != &self->stateMove) {
            x = y = 0.0f;
        }
        PLAYER_SetTarget__FP6PLAYERf(self, 0.3f);
        if (!(self->flags & 0x10)) {
            AddScaled(&target, &self->pos, &self->moby->forward, self->targetDistance);
            CAMDRIVER_SetTargetFacing__FPC4VEC3(&self->facing);
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 0, 0.0f, self->moby->object);
            CAMDRIVER_SetTargetJoyInputs__Fff(x, y);
            CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(&self->frameMotion);
            CAMDRIVER_SetDriftAzimuthScale__Ff(1.0f - self->drift);
        }
        CAMDRIVER_SetStrafing__Fb((self->flags >> 20) & 1);
    }
}
