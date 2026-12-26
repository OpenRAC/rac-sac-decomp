/* Ryno_Update__FP4Mobyf -- 1672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the RYNO: ends its firing animation, locks its reticles on the targets the player aims at,
 * and when the player fires launches one rocket from each barrel, with the flash of the muzzle.
 * The retail code also fetches the gadget's data without using it, keeps the transformed state twice,
 * copies the fourth component of the aim direction and sets the one of the flash position, although
 * neither is ever read, and computes the height of the look direction before it sets it to zero.
 */

typedef struct GadgetData GadgetData;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 at;                        /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x58];
    unsigned int flags;             /* 0x94 */
    char pad_98[0x114];
    VEC3 look;                      /* 0x1AC */
    char pad_1B8[0xAC];
    unsigned int lookFlags;         /* 0x264 */
} PLAYER;

typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct RynoState {
    PLAYER *owner;                  /* 0x00 */
    int mode;                       /* 0x04 */
    Reticle reticles[7];            /* 0x08 */
} RynoState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RynoState *state;               /* 0x58 */
    char pad_5C[0x14];
    float lifeTime;                 /* 0x70 */
} Moby;

typedef struct PLR_FLAGS {
    unsigned long buttons;          /* 0x00 */
    unsigned long unk_08;           /* 0x08 */
} PLR_FLAGS;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short autoFire;        /* 0x42 */
} GlobalVars;

typedef struct PLAYER_AutoAimConfig PLAYER_AutoAimConfig;
extern GlobalVars *pGV;
extern const VEC3 G_ZeroVector;
extern const VEC3 D_L03_002D7FC0[2][7];
extern const VEC3 D_L03_002D8078;
extern const unsigned int D_L03_002D8088[];
extern const unsigned int D_L03_002D8068[];
extern const PLAYER_AutoAimConfig D_L03_002D80A8;
extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_SetTargetAcquired__FP6PLAYER(PLAYER *player);
extern PLR_FLAGS PLAYER_GetFlags__FP6PLAYER(PLAYER *player);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);

extern unsigned int PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, int max,
    Moby **targets, VEC4 *out, const MATRIX4 *aim, const VEC3 *from, float range, int firstPerson, const PLAYER_AutoAimConfig *config);

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *out, const void *m, const VEC3 *v);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, unsigned char restart,
    unsigned char loop, float start);

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *reticle, const VEC3 *pos, int size, float scale);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);
extern void Ryno_Fire__FP4MobyPC4VEC3T1T0(Moby *self, const VEC3 *pos, const VEC3 *dir, Moby *target);
extern void Ryno_RynoceratorVaporize__FP4Moby(Moby *self);
extern void Ryno_HasFired__FP4Moby(Moby *self);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

extern void SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(unsigned int kind, const void *pos, const VEC3 *velocity,
    float size, float sizeRate, float life, float fadeTime, float spin, float gravity, unsigned int color, float drag, int blend,
    unsigned int texture, float unk13, int unk14, int unk15, int unk16);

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

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const void *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 1.0f / 1048576.0f) {
        Copy(out, fallback);
    } else {
        float length = sqrtf(lengthSq);

        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void SpawnSpark(unsigned int kind, const void *pos, const VEC3 *velocity, float size, float life,
    float fadeTime, float spin, float gravity, unsigned int color, int blend, unsigned int texture)
{
    SparkSprite_Spawn__FUiPC4VEC3T1ffffffUif14DRAW_BlendModeUifbT14_i(kind, pos, velocity, size, 0.0f, life, fadeTime,
        spin, gravity, color, 1.0f, blend, texture, 0.0f, 1, 0, 0);
}

static __inline__ int Bit(unsigned long flags, int n)
{
    return (int) (flags >> n) & 1;
}

/* Shows the flash of the muzzle. */
static __inline__ void ShowFlash(const VEC3 *muzzle)
{
    VEC4 pos;

    SetPoint(&pos, muzzle);
    SpawnSpark(0, &pos, &G_ZeroVector, 7.5f, 4.0f, 1.0f, 0.5f, 0.0f, D_L03_002D8068[0], 3, 0x59);
    SpawnSpark(0, &pos, &G_ZeroVector, 6.0f, 4.0f, 1.0f, -0.5f, 0.0f, D_L03_002D8068[1], 3, 0x1B);
    SpawnSpark(0, &pos, &G_ZeroVector, 5.0f, 4.0f, 1.0f, 0.2f, 0.0f, D_L03_002D8068[2], 3, 0x59);
}

void Ryno_Update__FP4Mobyf(Moby *self, float step)
{
/* Leaves the function when the condition does not hold. */
#define RETURN_UNLESS(condition) do { if (!(condition)) return; } while (0)

    RynoState *state = self->state;
    PLAYER *player = state->owner;
    PLR_FLAGS input;
    VEC3 muzzle;
    VEC4 direction;
    Moby *targets[8];
    const MATRIX4 *aim;
    int firstPerson;
    unsigned int form;
    int transformed;
    unsigned int count;
    Reticle *reticle;
    unsigned int i;

    GADGET_GetData__FUi(10);
    firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player) != 0;
    input = PLAYER_GetFlags__FP6PLAYER(player);
    aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
    transformed = GADGET_IsTransformed__FUi(10);
    form = transformed;
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, self, &D_L03_002D8078);
    self->lifeTime -= 1.0f;
    if (self->lifeTime < 0.0f)
        self->lifeTime = 0.0f;
    if (state->mode == 3 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        self->mode = 0;
        state->mode = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.1f, 0, 1, 0.0f);
    }
    direction = aim->up;
    count = PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig(
        player, D_L03_002D8088[transformed], targets, &direction, aim, &muzzle, 20.0f, firstPerson, &D_L03_002D80A8);
    i = 0;
    if (i < count) {
        reticle = state->reticles;
        do {
            VEC3 pos;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[i], &pos, 1, 0);
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(reticle, 1, targets[i], 1);
            Reticle_RenderScreen__FP7ReticlePC4VEC3if(reticle, &pos, 0, 1.0f);
            if (i == 0) {
                VEC3 look;

                FIRSTPERSON_SetTargetAcquired__FP6PLAYER(player);
                player->lookFlags |= 0x20000;
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[0], &look, 0, 0);
                Subtract(&player->look, &look, &player->pos);
                player->look.y = 0.0f;
                Normalize(&player->look);
            }
            i++;
            reticle++;
        } while (i < count);
    }
    RETURN_UNLESS(self->lifeTime == 0.0f);
    if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player) && Bit(input.buttons, 5) == 1
        && ((player->flags & 0x40) || (pGV->autoFire && (player->flags & 0x200)))) {
        VEC3 heading;

        {
            /* One rocket from each barrel, at its target or straight on. */
            unsigned int shot = 0;

            while (shot < D_L03_002D8088[transformed]) {
                VEC3 barrel;
                VEC3 offset;

                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&barrel, self, &D_L03_002D7FC0[form][shot]);
                if (shot < count) {
                    MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(targets[shot], &offset, 0, 0);
                    Subtract(&offset, &offset, &barrel);
                    NormalizeOr(&heading, &offset, &direction);
                    Ryno_Fire__FP4MobyPC4VEC3T1T0(self, &barrel, &heading, targets[shot]);
                } else {
                    Copy(&heading, &direction);
                    Ryno_Fire__FP4MobyPC4VEC3T1T0(self, &barrel, &heading, 0);
                }
                shot++;
            }
        }
        FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x1E, &muzzle);
        ShowFlash(&muzzle);
        if (transformed)
            Ryno_RynoceratorVaporize__FP4Moby(self);
        Ryno_HasFired__FP4Moby(self);
    }
}
