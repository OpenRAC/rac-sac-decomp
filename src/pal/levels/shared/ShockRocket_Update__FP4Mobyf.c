/* ShockRocket_Update__FP4Mobyf -- 1780 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the shock rocket launcher: finds its muzzle, ends its firing animation, locks its
 * reticles on the targets the player aims at, charges it while the fire button is held when
 * it has been improved, and fires one rocket per charge.
 * As in the retail code, the data of the gadget is also asked for once at the start and not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 at;                        /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PlayerButtons {
    char pad_00[0x14];
    unsigned int held;              /* 0x14 */
} PlayerButtons;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x44];
    PlayerButtons buttons;          /* 0x80 */
    char pad_98[0x114];
    VEC3 look;                      /* 0x1AC */
    char pad_1B8[0xA8];
    unsigned long flags;            /* 0x260 */
    char pad_268[0x124];
    unsigned char hasMuzzle;        /* 0x38C */
    VEC3 muzzlePos;                 /* 0x390 */
    VEC3 muzzleVelocity;            /* 0x39C */
} PLAYER;

typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct ShockRocketState {
    PLAYER *owner;                  /* 0x00 */
    VEC3 muzzle;                    /* 0x04 */
    float cooldown;                 /* 0x10 */
    int mode;                       /* 0x14 */
    float charge;                   /* 0x18 */
    int unk_1C;                     /* 0x1C */
    Reticle reticles[4];            /* 0x20 */
    unsigned char unk_C0;           /* 0xC0 */
} ShockRocketState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char animDone;         /* 0x45 */
    char pad_46[0x12];
    ShockRocketState *state;               /* 0x58 */
} Moby;

typedef struct PlayerFlags {
    unsigned int buttons;           /* 0x00 */
    unsigned int unk_04;            /* 0x04 */
    unsigned long unk_08;           /* 0x08 */
} PlayerFlags;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short autoFire;        /* 0x42 */
} GlobalVars;

typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

extern GlobalVars *pGV;
extern PLAYER *g_pActivePlayer;
extern const VEC3 D_L03_002D83F8;
extern const VEC3 D_L03_002D8348;
extern const VEC3 D_L03_002D8358[];
extern const unsigned char D_L03_002D8388[][4];
extern const SOUND_ASSET_HANDLE D_L03_003DABC0;
extern const PLAYER_AutoAimConfig D_L03_002D83D8;
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int fptoui(float x);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(PLAYER *player, const VEC3 *a, const VEC3 *b, float c, float d, float e, int f);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_SetTargetAcquired__FP6PLAYER(PLAYER *player);
extern PlayerFlags PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);

extern unsigned int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, int max,
    Moby **targets, VEC4 *out, const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const PLAYER_AutoAimConfig *config);

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *out, const void *m, const VEC3 *v);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int size, float scale);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float a, float b,
    int c, float d, int e, int f);

extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void ShockRocket_Fire__FP4MobyPC4VEC3T1PP4MobyUi(Moby *self, const VEC3 *pos, const VEC3 *directions, Moby **targets, unsigned int count);
extern void ShockRocket_UpdateStaticMod__FP4Moby(Moby *self);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const void *in)
{
    out->x = ((const VEC3 *) in)->x;
    out->y = ((const VEC3 *) in)->y;
    out->z = ((const VEC3 *) in)->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 1.0f / 1048576.0f)
        return;
    scale = 1.0f / sqrtf(lengthSq);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ const int *PickClamped(const int *value, const int *low, const int *high)
{
    if (!(*value < *low))
        return *high < *value ? high : value;
    return low;
}

static __inline__ int Clamp(int value, int low, int high)
{
    return *PickClamped(&value, &low, &high);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Set(float *a, float b) { *a = b; }
static __inline__ float Limit(const float *a, float b) { return *Min(a, &b); }

void ShockRocket_Update__FP4Mobyf(Moby *self, float step)
{
    ShockRocketState *state;
    PLAYER *player;
    VEC3 pos;
    PlayerFlags input;
    VEC4 direction;
    Moby *targets[4];
    int charging;
    unsigned int shots;
    const MATRIX4 *aim;
    int firstPerson;
    unsigned int count;
    unsigned int i;
    Reticle *reticle;
    VEC3 look;

    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L03_002D83F8, &D_L03_002D8348, 0.6f, 0.4f, 20.0f, 1);
    state = self->state;
    player = state->owner;
    GADGET_GetData__FUi(5);
    if (player->hasMuzzle) {
        Copy(&state->muzzle, &player->muzzlePos);
        Scale(&pos, &player->muzzleVelocity, 0.02f);
        Add(&state->muzzle, &state->muzzle, &pos);
    } else {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->muzzle, self, &D_L03_002D8348);
    }
    state->cooldown -= 1.0f;
    if (state->cooldown < 0.0f)
        state->cooldown = 0.0f;
    if (state->mode == 2 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        self->animDone = 0;
        state->mode = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.1f, 0, 1, 0.0f);
    }
    shots = 1;
    charging = GADGET_GetData__FUi(5)->level >= 3;
    if (charging)
        shots = Clamp((int) state->charge + 1, shots, 4);
    input = PLAYER_GetFlags__FP6PLAYER(player);
    i = 0;
    aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
    direction = aim->up;
    firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);
    count = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
        player, shots, targets, &direction, PLAYER_GetAimMatrix__FP6PLAYER(player), &state->muzzle, 25.0f, firstPerson, &D_L03_002D83D8);
    if (i < count) {
        do {
            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[i], &pos, 1, 0);
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticles[i], 1, targets[i], 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(&state->reticles[i], &pos, 0, 1.0f);
            if (i == 0) {
                FIRSTPERSON_SetTargetAcquired__FP6PLAYER(player);
                player->flags |= 1UL << 49;
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[0], &look, 0, 0);
                Subtract(&player->look, &look, &player->pos);
                player->look.y = 0.0f;
                Normalize(&player->look);
            }
            i++;
        } while (i < count);
    }
    state->unk_1C = 0;
    state->unk_C0 = 0;
    if (state->cooldown == 0.0f && (input.buttons & 0x20) && (self->animDone == 0 || self->animDone == 8)) {
        int fire = 0;
        const PlayerButtons *buttons = &player->buttons;

        if (charging) {
            if ((buttons->held & 0x40) || (pGV->autoFire && (buttons->held & 0x200))) {
                float charge = state->charge;
                unsigned int before = fptoui(charge);

                Set(&state->charge, charge + 2.0f * (1.0f / 25.0f));
                state->charge = Limit(&state->charge, 4.0f);
                if (fptoui(state->charge) > before)
                    HUDSOUND_Play__F9eHUDSOUND(6);
            } else if (state->charge != 0.0f) {
                fire = 1;
            }
        } else if ((buttons->held & 0x40) || (pGV->autoFire && (buttons->held & 0x200))) {
            fire = 1;
        }
        if (fire) {
            if (!WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)) {
                state->charge = 0.0f;
                fire = 0;
                state->cooldown = 60.0f;
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DABC0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
            if (fire) {
                VEC3 directions[4];
                unsigned int target = 0;
                unsigned int shot;

                for (shot = 0; shot < shots; shot++) {
                    if (firstPerson && shots == 1)
                        Copy(&directions[shot], &direction);
                    else if (shot == 0 && targets[target])
                        Copy(&directions[shot], &direction);
                    else
                        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&directions[shot], aim, &D_L03_002D8358[D_L03_002D8388[shots - 1][shot]]);
                    target++;
                    if (target >= 4 || targets[target] == 0)
                        target = 0;
                }
                ShockRocket_Fire__FP4MobyPC4VEC3T1PP4MobyUi(self, &state->muzzle, directions, targets, shots);
            }
        }
    }
    ShockRocket_UpdateStaticMod__FP4Moby(self);
}
