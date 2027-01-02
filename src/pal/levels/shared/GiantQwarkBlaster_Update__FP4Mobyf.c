/* GiantQwarkBlaster_Update__FP4Mobyf -- 900 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the giant Qwark blaster: normal fire with its cool-down, buffered shot
 * and auto-aim reticle, then the wind-up, shooting and wind-down phases of the
 * mega blaster.
 *
 * When the mega blaster starts, a flag already known to be set is compared with
 * zero again to store it as 0 or 1; the retail code does the same.
 */

typedef struct VEC3 {
    float x, y, z;                          /* 0x00 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;                       /* 0x00 */
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    float m[4][4];                          /* 0x00 */
} MATRIX4;

typedef struct PLAYER PLAYER;
typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct BlasterState {
    PLAYER *player;                         /* 0x00 */
    float coolDown;                         /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    struct Moby *target;                    /* 0x30 */
    char pad_34[0x3C];
    float field_70;                         /* 0x70 */
    float random[4];                        /* 0x74 */
    unsigned char fireNow;                  /* 0x84 */
    unsigned char stopMega;                 /* 0x85 */
    unsigned char released;                 /* 0x86 */
} BlasterState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    BlasterState *state;                    /* 0x58 */
    char pad_5C[0x14];
    float field_70;                         /* 0x70 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;                /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern int G_levelId;
extern unsigned char g_skillPointTempData[];
extern VEC3 D_L05_00238630;
extern PLAYER_AutoAimConfig D_L05_002386D0;
extern unsigned char D_L05_00203410;

extern int CONTROLLER_GetButtonsDown__FUi(unsigned int controller);
extern void GiantQwarkBlaster_FireNormal__FP4Moby(Moby *moby);
extern void GiantQwarkBlaster_MegaBlasterShoot__FP4Moby(Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, VEC3 *out,
    const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const PLAYER_AutoAimConfig *config);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int predict, int useBone);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int mode, float scale);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);
extern int rand(void);

/* A random number from 0 to 1. */
#define RANDOM() ((float)rand() * (1.0f / 2147483648.0f))

void GiantQwarkBlaster_Update__FP4Mobyf(Moby *self, float dt)
{
    BlasterState *state = self->state;

    switch (self->phase) {
    case 0: {
        VEC3 muzzle;
        VEC3 aimPos;
        VEC4 targetPos;

        if (state->coolDown > 0.0f) {
            state->coolDown -= 1.0f;
        }
        if (self->mode != 3
            && (state->fireNow || state->coolDown <= 0.0f || (state->released && state->coolDown <= 2.0f))) {
            if ((CONTROLLER_GetButtonsDown__FUi(2) & 0x40)
                || (pGV->field_42 != 0 && (CONTROLLER_GetButtonsDown__FUi(2) & 0x200))) {
                if (G_levelId == 5) {
                    if (g_skillPointTempData[0xD] >= 1 && g_skillPointTempData[0xD] <= 0x3F) {
                        g_skillPointTempData[0xD] = 0x80;
                    }
                }
                state->fireNow = 0;
                GiantQwarkBlaster_FireNormal__FP4Moby(self);
            }
        } else if (!(CONTROLLER_GetButtonsDown__FUi(2) & 0x40)
            && (pGV->field_42 == 0 || !(CONTROLLER_GetButtonsDown__FUi(2) & 0x200))) {
            state->released = 1;
        }
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &self->matrix, &D_L05_00238630);
        state->target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(state->player, &aimPos,
            PLAYER_GetAimMatrix__FP6PLAYER(state->player), &muzzle, 200.0f,
            FIRSTPERSON_IsActive__FP6PLAYER(state->player), &D_L05_002386D0);
        if (state->target != 0) {
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(state->target, &targetPos, 1, 0);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, (const VEC3 *)&targetPos, 0, 1.0f);
        }
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            self->phase = 2;
            if (pGV->field_42 != 0) {
                D_L05_00203410 = pGV->field_42 != 0;
                pGV->field_42 = 0;
            }
            MOBY_SnapMobyAnim__FP4MobyUif(self, 5, 0.0f);
            state->field_70 = 0.6f;
            self->field_70 = 75.0f;
            state->stopMega = 0;
            state->random[0] = RANDOM();
            state->random[1] = RANDOM();
            state->random[2] = RANDOM();
            state->random[3] = RANDOM();
        }
        break;
    case 2:
        GiantQwarkBlaster_MegaBlasterShoot__FP4Moby(self);
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, 0);
            self->phase = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(self, 0, 0.0f);
        }
        break;
    }
}
