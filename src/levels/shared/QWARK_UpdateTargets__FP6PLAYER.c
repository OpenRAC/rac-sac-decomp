/* QWARK_UpdateTargets__FP6PLAYER -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Feeds the camera driver with Qwark's facing, position, motion and stick input
 * for this frame, then updates his target. The target position is cleared before
 * it is computed; the retail code does this too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct ApeGeomInstance;

struct Moby {
    char pad_00[0x10];
    VEC3 up;                        /* 0x10 */
};

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 facing;                    /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x60];
    float stickX;                   /* 0x09C */
    float stickY;                   /* 0x0A0 */
    char pad_0A4[0x1BC];
    struct Moby *moby;              /* 0x260 */
    unsigned int flags_0 : 20;      /* 0x264 */
    unsigned int strafing : 1;
    unsigned int flags_21 : 11;
    char pad_268[0x4F4];
    float targetOffsetY;            /* 0x75C */
    VEC3 frameMotion;               /* 0x760 */
    float driftScale;               /* 0x76C */
    char pad_770[0x348];
    StateMachine states;            /* 0xAB8 */
    char pad_AC0[0x18];
    State walk;                     /* 0xAD8 */
} PLAYER;

extern float g_plr_cam_targ_ofs_y;

extern void PLAYER_SetTarget__FP6PLAYERf(PLAYER *self, float range);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, struct ApeGeomInstance *inst);
extern void CAMDRIVER_SetStrafing__Fb(int on);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(const VEC3 *motion);
extern void CAMDRIVER_SetDriftAzimuthScale__Ff(float scale);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void QWARK_UpdateTargets__FP6PLAYER(PLAYER *self)
{
    if (self->moby != 0) {
        VEC3 target = { 0.0f, 0.0f, 0.0f };
        float stickX = self->stickX;
        float stickY = self->stickY;

        if (self->states.current != &self->walk)
            stickX = stickY = 0.0f;

        AddScaled(&target, &self->pos, &self->moby->up, self->targetOffsetY);
        CAMDRIVER_SetTargetFacing__FPC4VEC3(&self->facing);
        CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 0, 0.0f, 0);
        CAMDRIVER_SetTargetJoyInputs__Fff(stickX, stickY);
        CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(&self->frameMotion);
        CAMDRIVER_SetDriftAzimuthScale__Ff(1.0f - self->driftScale);
        PLAYER_SetTarget__FP6PLAYERf(self, 1.5f);
        self->targetOffsetY = g_plr_cam_targ_ofs_y;
        CAMDRIVER_SetStrafing__Fb(self->strafing);
    }
}
