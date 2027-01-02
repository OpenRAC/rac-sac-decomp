/* Blaster_Update__FP4Mobyf -- 4244 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the blaster (one or two guns) that the player holds.
 *
 * The routine first updates the second gun if there is one, reads the shot and gun positions and the aim direction of each gun, and
 * looks for targets. With the lock-on mod installed and the trigger held, up to twelve targets are looked for: a gun keeps its locked
 * target while it is still among them, forgets it when that target can no longer be hit, and otherwise locks a new one. Without it
 * each gun takes the next target found and nothing is locked. After thirteen updates with a lock the camera follows the target.
 *
 * The targets are then sorted (the one nearest to a point twenty units to the side of the player goes to the second gun), marked on the
 * screen, and used for the aim of the guns, the directions of the arms and the direction that the player faces. The rest runs the
 * cool down, the glow and muzzle flash, the end of the shot animation, and the trigger: hand 0 fires at once, hand 1 is the second
 * shot of a pair of guns, -1 is no shot.
 *
 * The retail code also reads the gadget data once at the start and the animation time of the player without using them, and tests a
 * mode that it has just set to zero. The number of the aim configuration and the flag of a new lock are always 1: the number is still
 * multiplied by the size of an entry, and the flag has a register of its own, set before the loop. The height of the facing direction
 * is computed and then set to zero. Without a target the directions of the arms are copied without having been set. A locked target
 * that is found again is stored back over the same value, and the fourth component of the point that the player faces is stored but
 * never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct PlayerFlags {
    unsigned int bits;              /* 0x00 */
    unsigned int pad_04[3];         /* 0x04 */
} PlayerFlags;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altFire;         /* 0x42 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

typedef struct PLAYER_AutoAimConfig {
    char pad_00[0x1C];
} PLAYER_AutoAimConfig;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

struct Moby;

typedef struct MobyType {
    char pad_00[0x1C];
    void (*update)(struct Moby *self);  /* 0x1C */
    char pad_20[0x2B];
    unsigned char targetable;       /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct BlasterState *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct PLAYER {
    VEC4 right;                     /* 0x000 */
    VEC4 up;                        /* 0x010 */
    VEC4 forward;                   /* 0x020 */
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x58];
    int buttons;                    /* 0x094 */
    char pad_098[0x114];
    VEC3 faceDir;                   /* 0x1AC */
    int field_1B8;
    VEC3 leftDir;                   /* 0x1BC */
    VEC3 rightDir;                  /* 0x1C8 */
    char pad_1D4[0x8C];
    Moby *moby;                     /* 0x260 */
    unsigned long long flags_0 : 17;    /* 0x264 */
    unsigned long long useFaceDir : 1;
    char pad_268[0x100];
    int weapon;                     /* 0x368 */
    char pad_36C[0x1C];
    float rangeScale;               /* 0x388 */
    char pad_38C[0x30];
    int field_3BC;                  /* 0x3BC */
    char pad_3C0[0x6F4];
    short state;                    /* 0xAB4 */
    short field_AB6;                /* 0xAB6 */
} PLAYER;

typedef struct BlasterState {
    PLAYER *player;                 /* 0x00 */
    float coolDown;                 /* 0x04 */
    int animState;                  /* 0x08 */
    Moby *second;                   /* 0x0C */
    Moby *targets[2];               /* 0x10 */
    Reticle reticles[2];            /* 0x18 */
    char light[0x24];               /* 0x68 */
    char glow[0x28];                /* 0x8C */
    float animTime;                 /* 0xB4 */
    unsigned char fired;            /* 0xB8 */
    unsigned char secondShot;       /* 0xB9 */
    bool locked[2];                 /* 0xBA */
    unsigned int lockTime;          /* 0xBC */
    float shotDelay;                /* 0xC0 */
} BlasterState;

extern "C" {

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern float g_blasterShot_range;
extern float g_blasterShot_lockOnFudge;
extern PLAYER_AutoAimConfig D_L03_002D65B8[];
extern VEC4 D_L03_002D65F0;
extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_SetTargetAcquired__FP6PLAYER(PLAYER *player);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const void *m, const VEC4 *v);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);

extern unsigned int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player,
    int max, Moby **found, VEC4 *dir, const MATRIX4 *aim, const VEC4 *from, float range, int firstPerson,
    const PLAYER_AutoAimConfig *config);

extern float CAMERA_GetFov__Fv(void);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const VEC4 *target, float a, float b, int restart);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const void *pos, int flags, float scale);
extern void PLAYER_SetAlwaysStrafe__FP6PLAYERb(PLAYER *player, int enabled);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, void *out, int towardsCamera, int useDefaultHeight);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *out, int towardsCamera, int useDefaultHeight);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(PLAYER *player);
extern void WEAPON_PlayOutOfAmmoSound__FP4Moby(Moby *self);
extern void BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf(Moby *self, void *glow, float offset);
extern void BlasterShared_DrawLight__FP16BlasterLightVars(void *light);
extern void BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars(Moby *self, void *light);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern void Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(Moby *self, VEC4 *out, unsigned int *count, signed char hand);
extern int Blaster_Fire__FP4MobyPC4VEC4T1ScUi(Moby *self, const VEC4 *from, VEC4 *dir, signed char hand, unsigned int count);

}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    return (a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetMode(Moby *moby, int mode)
{
    if (moby != 0 && moby->mode >= 4 && moby->mode < 0xFE)
        moby->mode = mode;
}

extern "C" void Blaster_Update__FP4Mobyf(Moby *self, float dt)
{
#define TRIGGER_DOWN(player) \
    (((player)->buttons & 0x40) || (pGV->altFire && ((player)->buttons & 0x200)))

    int firstPerson;
    unsigned int gunCount;
    unsigned int targetCount;
    int lockedOn;
    unsigned int i;
    float range;
    int hand;
    int config = 1;
    unsigned int count;
    Moby *target;
    BlasterState *state = self->state;
    PLAYER *player = state->player;
    VEC4 shotPos[2];
    VEC4 aim[2];
    VEC4 gunPos[2];
    Moby *targets[2];

    if (state->second) {
        state->second->type->update(state->second);
    }
    gunCount = 1;
    GADGET_GetData__FUi(2);
    firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);
    if (state->second) {
        gunCount = 2;
    }
    for (i = 0; i < gunCount; i++) {
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&shotPos[i], self, &D_L03_002D65F0);
        Copy4(&aim[i], &PLAYER_GetAimMatrix__FP6PLAYER(player)->row[2]);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&gunPos[i], i == 1 ? state->second : self, &D_L03_002D65F0);
    }
    memset(targets, 0, sizeof(targets));
    targetCount = 0;
    lockedOn = 0;
    range = g_blasterShot_range * player->rangeScale;
    {
        Moby *found[12];

        if (GADGET_IsModInstalled__FUiUi(2, 2) && TRIGGER_DOWN(player) && player->state != 0x1D) {
            unsigned int foundCount;

            memset(found, 0, sizeof(found));
            foundCount = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(player, 12, found,
                aim, PLAYER_GetAimMatrix__FP6PLAYER(player), shotPos, range - g_blasterShot_lockOnFudge, firstPerson,
                &D_L03_002D65B8[config]);
            int locked = 1;

            for (unsigned int i = 0; i < gunCount; i++) {
                if (state->locked[i]) {
                    int kept = 0;

                    for (int j = foundCount - 1; j >= 0; j--) {
                        if (found[j] == state->targets[i] && found[j]->type->targetable == 1) {
                            state->targets[i] = found[j];
                            targetCount++;
                            lockedOn = 1;
                            kept = 1;
                            targets[i] = found[j];
                        }
                    }
                    if (!kept) {
                        targets[i] = 0;
                        if ((state->targets[i]->flags & 0x40F) != 1) {
                            state->targets[i] = 0;
                            state->locked[i] = 0;
                        }
                    }
                } else if (i < foundCount) {
                    targets[i] = found[i];
                    state->targets[i] = found[i];
                    state->locked[i] = locked;
                    state->lockTime = 0;
                }
            }
        } else {
            unsigned int foundCount = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(player, gunCount, found,
                aim, PLAYER_GetAimMatrix__FP6PLAYER(player), shotPos, range - g_blasterShot_lockOnFudge, firstPerson,
                &D_L03_002D65B8[config]);
            for (unsigned int i = 0; i < gunCount; i++) {
                if (i < foundCount) {
                    targetCount++;
                    targets[i] = found[i];
                } else {
                    targets[i] = 0;
                }
                state->targets[i] = 0;
                state->locked[i] = 0;
            }
        }
    }

    if (lockedOn && (targets[0] || targets[1])) {
        state->lockTime++;
        if (state->lockTime >= 13) {
            if (targets[0]) {
                CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&targets[0]->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
                Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticles[0], 1, targets[0], 1);
            } else {
                CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(&targets[1]->pos, 1.0f, -CAMERA_GetFov__Fv(), 0);
                Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticles[1], 1, targets[1], 1);
            }
            PLAYER_SetAlwaysStrafe__FP6PLAYERb(g_pActivePlayer, 1);
        }
    } else {
        PLAYER_SetAlwaysStrafe__FP6PLAYERb(g_pActivePlayer, 0);
        state->lockTime = 0;
    }

    {
        VEC3 dir[2];

        if (targetCount) {
            VEC4 targetPos;
            VEC4 along;

            if (targetCount == 2) {
                AddScaled((VEC3 *)&targetPos, (VEC3 *)&player->moby->pos,
                    (const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(player)->row[0], 20.0f);
                if (DistanceSquared((VEC3 *)&targets[0]->pos, (VEC3 *)&targetPos)
                    < DistanceSquared((VEC3 *)&targets[1]->pos, (VEC3 *)&targetPos)) {
                    target = targets[1];
                    targets[1] = targets[0];
                    targets[0] = target;
                }
            } else if (targets[1] && !targets[0]) {
                targets[0] = targets[1];
            }
            for (unsigned int i = 0; i < targetCount; i++) {
                if (targets[i]) {
                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[i], &targetPos, 1, 0);
                    Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticles[i], 1, targets[i], 1);
                    Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticles[i], &targetPos, 0, 1.0f);
                }
            }
            FIRSTPERSON_SetTargetAcquired__FP6PLAYER(player);
            for (unsigned int i = 0; i < targetCount; i++) {
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(targets[i], &targetPos, 0, 0);
                Subtract((VEC3 *)&aim[i], (VEC3 *)&targetPos, (VEC3 *)&gunPos[i]);
                Normalize((VEC3 *)&aim[i]);
                Subtract(&dir[i], (VEC3 *)&targets[i]->pos, &player->pos);
                Normalize(&dir[i]);
                Scale((VEC3 *)&along, (VEC3 *)&player->up, Dot(&dir[i], (VEC3 *)&player->up));
                Subtract(&dir[i], &dir[i], (VEC3 *)&along);
                Normalize(&dir[i]);
            }
            if (gunCount == 2 && targetCount == 2) {
                targetPos.x = (targets[0]->pos.x + targets[1]->pos.x) * 0.5f;
                targetPos.y = (targets[0]->pos.y + targets[1]->pos.y) * 0.5f;
                targetPos.z = (targets[0]->pos.z + targets[1]->pos.z) * 0.5f;
                targetPos.w = 1.0f;
            } else {
                if (gunCount == 2) {
                    VEC4 otherPos;

                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(targets[0], &otherPos, 0, 0);
                    Subtract((VEC3 *)&aim[1], (VEC3 *)&otherPos, (VEC3 *)&gunPos[1]);
                    Normalize((VEC3 *)&aim[1]);
                    Subtract(&dir[1], (VEC3 *)&targets[0]->pos, &player->pos);
                    Normalize(&dir[1]);
                }
                Copy4(&targetPos, &targets[0]->pos);
            }
            player->useFaceDir = 1;
            Subtract(&player->faceDir, (VEC3 *)&targetPos, &player->pos);
            player->faceDir.y = 0.0f;
            Normalize(&player->faceDir);
        }
        if (gunCount == 2) {
            Copy3(&player->leftDir, &dir[0]);
            Copy3(&player->rightDir, &dir[1]);
        } else {
            Copy3(&player->leftDir, &dir[0]);
            Copy3(&player->rightDir, (const VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(player)->row[2]);
        }

        state->coolDown -= dt;
        if (state->coolDown < 0.0f) {
            state->coolDown = 0.0f;
        }
        if (state->animTime != 0.0f) {
            state->animTime += dt;
            if (state->animTime < 9.0f * (1.0f / 25.0f) && state->animTime > 5.0f * (1.0f / 25.0f) && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)
                && gunCount == 2 && state->fired && TRIGGER_DOWN(player)) {
                state->secondShot = 1;
            }
        }
        if (state->player->weapon != 0x19) {
            GadgetData *gadget = GADGET_GetData__FUi(2);
            float offset = 0.0f;

            if (gadget->level >= 3) {
                offset = 0.15f;
            }
            BlasterShared_HandleBlasterGlow__FP4MobyP15BlasterGlowVarsf(self, state->glow, offset);
            BlasterShared_DrawMuzzleFlash__FP4MobyP16BlasterLightVars(self, state->light);
        }
        if (state->animState == 2) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) || (state->animTime > 9.0f * (1.0f / 25.0f) && !state->secondShot)) {
                self->mode = 0;
                state->animState = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.1f, 0, 1, 0.0f);
                SetMode(self, 0);
                if (player->state == 0x3D) {
                    player->field_AB6 = 0;
                    player->field_3BC = 0x5B;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, 0x5B, 0.2f, 0, 1, 0.0f);
                }
                state->animTime = 0.0f;
                state->secondShot = 0;
            }
        }
        {
            PlayerFlags flags = PLAYER_GetFlags__FP6PLAYER(player);

            hand = -1;
            MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
            if (state->coolDown == 0.0f && (flags.bits & 0x20) && (self->mode == 0 || self->mode == 4)) {
                if (TRIGGER_DOWN(player)) {
                    if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)) {
                        state->fired = 1;
                        hand = 0;
                        if (gunCount == 2) {
                            self->mode = 6;
                        } else {
                            if (player->state == 5) {
                                state->shotDelay = 10.0f;
                            }
                            self->mode = 4;
                        }
                    } else {
                        WEAPON_PlayOutOfAmmoSound__FP4Moby(self);
                        state->coolDown = 15.0f * (1.0f / 25.0f);
                    }
                }
            } else if (state->animTime > 13.0f * (1.0f / 25.0f) && state->secondShot) {
                state->fired = 0;
                hand = 1;
            }
        }
        if (state->shotDelay != 0.0f) {
            state->shotDelay -= 1.0f;
            if (state->shotDelay <= 0.0f) {
                state->shotDelay = 0.0f;
                hand = 0;
            } else {
                hand = -1;
            }
        }
        if (hand != -1) {
            count = 0;
            Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(self, shotPos, &count, hand);
            Blaster_Fire__FP4MobyPC4VEC4T1ScUi(self, shotPos, aim, hand, count);
        }
        BlasterShared_DrawLight__FP16BlasterLightVars(state->light);
    }
}
