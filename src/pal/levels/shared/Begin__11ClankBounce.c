/* Begin__11ClankBounce -- 1288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the bounce of Clank: takes two hit points when he has more than two, finds
 * a landing place, turns him towards it and starts the flame, sound and animation of
 * the flight. The w components of the matrix are written twice for its right and up
 * rows. The original also tests an unsigned count for not being negative, which
 * always holds. The results of the sound and flame calls are not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;
typedef struct SoundHandle { int id; } SoundHandle;
typedef struct MobyFlameConfig MobyFlameConfig;
typedef struct MobyFlameEffect MobyFlameEffect;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct MU_ParabolaConfig {
    float duration;                 /* 0x00 */
    VEC3 start;                     /* 0x04 */
    VEC3 end;                       /* 0x10 */
    VEC3 velocity;                  /* 0x1C */
    VEC3 gravity;                   /* 0x28 */
    char pad_34[0x18];
} MU_ParabolaConfig;

typedef struct BounceData {
    MU_ParabolaConfig path;         /* 0x00 */
    VEC3 land;                      /* 0x4C */
    float time;                     /* 0x58 */
    float rate;                     /* 0x5C */
    unsigned char landed;           /* 0x60 */
    unsigned char found;            /* 0x61 */
} BounceData;

typedef struct HitPoints {
    float current;                  /* 0x00 */
    float maximum;                  /* 0x04 */
} HitPoints;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x10];
    float health;                   /* 0x274 */
    char pad_278[0x14];
    unsigned int unk_28C;           /* 0x28C */
    char pad_290[0x12C];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0x980];
    char armStates[0x14];           /* 0xD40 */
    State state_D54;                /* 0xD54 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0xC];
    BounceData *data;               /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const SoundHandle D_L01_003ACAB0;
extern const MobyFlameConfig D_L01_002AB410;
extern const MobyFlameEffect G_mobyFlameDefaultEffect;
extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(void *machine, State *state);
extern HitPoints PLAYER_GetHitPoints__Fv(void);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void HUD_ShowHealth__Fi(int frames);
extern int Clank_GetBestBounceLand__FP17MU_ParabolaConfigP4VEC3P5CLANKf(MU_ParabolaConfig *config, VEC3 *land, PLAYER *clank, float time);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, PLAYER *owner, int strength, int attach, const MobyFlameEffect *effect, const VEC3 *offset);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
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

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

static __inline__ void Scale(VEC3 *v, float scale)
{
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Gives a vector the length one; false when it is too short for that. */
static __inline__ unsigned char TryNormalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-07f)
        return 0;
    Scale(v, 1.0f / sqrtf(len2));
    return 1;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix from its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross((VEC3 *)&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((VEC3 *)&m->right);
    Cross((VEC3 *)&m->up, (VEC3 *)&m->forward, (VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void LoseHitPoints(PLAYER *player, HitPoints hitPoints)
{
    if (hitPoints.current > 2.0f && (float)player->unk_28C >= 0.0f)
        player->health = hitPoints.current - 2.0f;
}

void Begin__11ClankBounce(State *self)
{
    PLAYER *player = self->machine->player;
    BounceData *data = self->machine->data;

    SetActiveState__12StateMachineP5State(player->armStates, &player->state_D54);
    LoseHitPoints(player, PLAYER_GetHitPoints__Fv());
    GLOBALVARS_ResetBoltMultiplier__Fv();
    HUD_ShowHealth__Fi(75);
    data->found = Clank_GetBestBounceLand__FP17MU_ParabolaConfigP4VEC3P5CLANKf(&data->path, &data->land, player, 1.0f);
    if (data->found) {
        MATRIX4 matrix;

        Subtract((VEC3 *)&matrix.forward, &data->land, &player->pos);
        if (TryNormalize((VEC3 *)&matrix.forward)) {
            VEC3 middle;
            float speed;

            BuildBasis(&matrix, &G_UpVector);
            CopyVec((VEC3 *)&matrix.pos, &g_pActivePlayer->pos);
            SetAffine(&matrix);
            speed = 0.15f;
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &matrix);
            data->landed = 0;
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(player->moby, &D_L01_003ACAB0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(player->moby, &D_L01_002AB410, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
            PlayAnim(player, 0x89, 0.15f);
            CopyVec(&middle, MU_Parabola__FP17MU_ParabolaConfigf(&data->path, data->path.duration * 0.5f));
            data->rate = speed / (Distance(&middle, &player->moby->pos) + Distance(&data->land, &middle));
            data->time = 0.0f;
        } else {
            data->found = 0;
        }
    }
}
