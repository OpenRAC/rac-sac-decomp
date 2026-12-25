/* QwarkBlaster_Update__FP4Mobyf -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires Qwark's blaster on the trigger, remembering a release between two shots, and aims it:
 * the target found by the auto aim gets the reticle and Qwark turns toward it.
 * The y of the aim direction is written twice, first as a difference and then as zero.
 * The position found by the auto aim is not read.
 * After a release the cooldown is tested again for not being negative, which is already known there.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct Reticle { char pad_00[0x28]; } Reticle;
typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;

struct PlayerFlags {
    unsigned int flags;                     /* 0x00 */
    unsigned char pad_04[0xC];
};

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altFire;                 /* 0x42 */
} GlobalVars;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                               /* 0x030 */
    char pad_040[0x16C];
    VEC4 aimDir;                            /* 0x1AC */
    char pad_1BC[0xA8];
    unsigned int flags;                     /* 0x264 */
} PLAYER;

typedef struct QwarkBlasterState {
    PLAYER *player;                         /* 0x00 */
    int cooldown;                           /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    struct Moby *target;                    /* 0x30 */
    unsigned char released;                 /* 0x34 */
} QwarkBlasterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    QwarkBlasterState *state;               /* 0x58 */
} Moby;

extern GlobalVars *pGV;
extern int G_levelId;
extern const VEC3 D_L11_002C6B98;
extern const PLAYER_AutoAimConfig D_L11_002C6BE8;

extern void HUD_HideAmmoCounter__FUi(unsigned int player);
extern struct PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int port);
extern void QwarkBlaster_FireNormal__FP4Moby(Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, VEC3 *out,
    const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const PLAYER_AutoAimConfig *config);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int enabled, void *target, int type);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int predict, int useBone);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int flags, float scale);
extern float sqrtf(float x);

static __inline__ int CanShoot(PLAYER *player)
{
    return PLAYER_GetFlags__FP6PLAYER(player).flags & 0x20;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void QwarkBlaster_Update__FP4Mobyf(Moby *moby, float time)
{
    QwarkBlasterState *state = moby->state;

    HUD_HideAmmoCounter__FUi(0x32);
    state->cooldown--;
    if (CanShoot(state->player)) {
        if (state->cooldown <= 0 || (state->released && (state->cooldown >= 0 && state->cooldown < 7))) {
            if ((CONTROLLER_GetButtonsPressedRightNow__FUi(2) & 0x40)
                || (pGV->altFire && (CONTROLLER_GetButtonsPressedRightNow__FUi(2) & 0x200))) {
                QwarkBlaster_FireNormal__FP4Moby(moby);
            }
        } else if (!(CONTROLLER_GetButtonsPressedRightNow__FUi(2) & 0x40)
            && (!pGV->altFire || !(CONTROLLER_GetButtonsPressedRightNow__FUi(2) & 0x200))) {
            state->released = 1;
        }
    }
    {
        VEC3 muzzle;
        VEC3 aimPos;
        VEC4 targetPos;
        float range;

        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, (const MATRIX4 *)moby, &D_L11_002C6B98);
        range = 50.0f;
        if (G_levelId == 23) {
            range = 35.0f;
        }
        state->target = PLAYER_AutoAim__FP6PLAYERP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(state->player,
            &aimPos, PLAYER_GetAimMatrix__FP6PLAYER(state->player), &muzzle, range,
            FIRSTPERSON_IsActive__FP6PLAYER(state->player), &D_L11_002C6BE8);
        if (state->target) {
            PLAYER *player;

            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, state->target, 1);
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(state->target, &targetPos, 1, 0);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticle, (const VEC3 *)&targetPos, 0, 3.0f);
            player = state->player;
            player->flags |= 0x20000;
            Subtract(&player->aimDir, &state->target->pos, &player->pos);
            player->aimDir.y = 0.0f;
            Normalize(&player->aimDir);
        }
    }
}
