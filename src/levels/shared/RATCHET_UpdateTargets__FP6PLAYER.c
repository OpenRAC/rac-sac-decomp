/* RATCHET_UpdateTargets__FP6PLAYER -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Feeds the camera driver with the player's facing, position, collision and
 * stick input for this frame, then updates the player's target. The
 * target position is cleared first and always overwritten before it is read;
 * the retail code clears it as well.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct ApeGeomInstance;

struct Moby {
    char pad_00[0x10];
    VEC3 up;                        /* 0x10 */
};

typedef struct PLR_FLAGS {
    unsigned int flags_0 : 4;       /* 0x264 */
    unsigned char targetOnly : 1;
    unsigned int flags_5 : 15;
    unsigned char strafing : 1;
    unsigned int flags_21 : 11;
    unsigned int unk_04[3];
} PLR_FLAGS;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 facing;                    /* 0x020 */
    char pad_02C[0x4];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x60];
    float stickX;                   /* 0x09C */
    float stickY;                   /* 0x0A0 */
    char pad_0A4[0x134];
    float groundHeight;             /* 0x1D8 */
    char pad_1DC[0x4D];
    unsigned char onGround;         /* 0x229 */
    char pad_22A[0x36];
    struct Moby *moby;              /* 0x260 */
    PLR_FLAGS flags;
    char pad_274[0x4E8];
    float targetOffsetY;            /* 0x75C */
    VEC3 frameMotion;               /* 0x760 */
    float driftScale;               /* 0x76C */
    char pad_770[0x344];
    short state;                    /* 0xAB4 */
} __attribute__((aligned(16))) PLAYER;

extern float g_plr_cam_targ_ofs_y;
extern unsigned char g_grindrail_inGrindlock;

extern int RATCHET_IsJumping__Fv(void);
extern void PLAYER_SetTarget__FP6PLAYERf(PLAYER *self, float range);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int snap, float time, struct ApeGeomInstance *inst);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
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

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ float MaxHeight(const float *ground, float height)
{
    return *Max(&height, ground);
}

static __inline__ unsigned char IsStrafing(const PLR_FLAGS *flags)
{
    return flags->strafing;
}

void RATCHET_UpdateTargets__FP6PLAYER(PLAYER *self)
{
    if (self->moby != 0) {
        VEC3 target = { 0.0f, 0.0f, 0.0f };
        float stickX = self->stickX;
        float stickY = self->stickY;

        if (self->state != 2)
            stickX = stickY = 0.0f;

        if (self->flags.targetOnly) {
            PLAYER_SetTarget__FP6PLAYERf(self, 0.6f);
            return;
        }
        if (self->state == 0x23)
            return;

        AddScaled(&target, &self->pos, &self->moby->up, self->targetOffsetY);
        CAMDRIVER_SetTargetFacing__FPC4VEC3(&self->facing);

        if (self->state == 0x19) {
            VEC3 pos;

            pos.x = target.x;
            pos.z = target.z;
            pos.y = self->groundHeight + 0.1f;
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&pos, 0, 0.0f, 0);
        } else if (self->state != 0x30) {
            if (RATCHET_IsJumping__Fv() && self->onGround)
                target.y = MaxHeight(&self->groundHeight, self->pos.y - 2.0f) + self->targetOffsetY;
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&target, 0, 0.0f, 0);
        }

        if (IsStrafing(&self->flags) && self->state != 0x18) {
            int collide = 1;

            if (self->state == 0x30 && g_grindrail_inGrindlock)
                collide = 0;
            CAMDRIVER_SetCollision__FbN20(collide, 1, 0);
            CAMDRIVER_SetStrafing__Fb(1);
        } else {
            CAMDRIVER_SetTargetJoyInputs__Fff(stickX, stickY);
        }
        CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(&self->frameMotion);
        CAMDRIVER_SetDriftAzimuthScale__Ff(1.0f - self->driftScale);
        PLAYER_SetTarget__FP6PLAYERf(self, 0.6f);
        self->targetOffsetY = g_plr_cam_targ_ofs_y;
    }
}
