/* KudzuEye_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 2052 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Handles a hit on the kudzu eye: knocks a touching vehicle away, reflects its
 * own shots, and otherwise takes health off, moving the fight to its next stage
 * or to the death scene.
 * For a reflected shot the retail code also stores the reversed direction in a
 * local and never reads it; the stores are kept.
 */

typedef struct VEC3 {
    float x, y, z;                  /* 0x00 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;               /* 0x00 */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby Moby;

/* The object behind a moby that can be pushed around. */
typedef struct Pushable {
    int unk_00;                     /* 0x00 */
    struct PushableVtable *vtable;  /* 0x04 */
} Pushable;

typedef struct PushableVtable {
    char pad_00[8];
    short pushOffset;               /* 0x08 */
    short pushIndex;                /* 0x0A */
    int (*push)(void *self, Moby *moby, const VEC3 *direction, int a, int b);   /* 0x0C */
} PushableVtable;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
    char pad_14[0x1C];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct AnimMixer {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimMixer;

typedef struct KudzuEyeParams {
    Moby *links[3];                 /* 0x00 */
} KudzuEyeParams;

typedef struct KudzuEyeState {
    char pad_000[8];
    MATRIX4 camera;                 /* 0x008 */
    char pad_048[0x114];
    VEC3 shotDirection;             /* 0x15C */
    VEC3 shotStart;                 /* 0x168 */
    char pad_174[0x18];
    float unk_18C;                  /* 0x18C */
    char pad_190[8];
    float unk_198;                  /* 0x198 */
    float healthScale;              /* 0x19C */
    float recentDamage;             /* 0x1A0 */
    unsigned int flags;             /* 0x1A4 */
    unsigned char stage;            /* 0x1A8 */
} KudzuEyeState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    AnimMixer *mixer;               /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
};

typedef struct StateMachine {
    char pad_00[0xDC];
} StateMachine;

typedef struct State {
    int field_00;
} State;

typedef struct PLAYER {
    char pad_00[0xAB8];
    StateMachine machine;           /* 0xAB8 */
    State scriptedState;            /* 0xB94 */
} PLAYER;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct Range {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} Range;

typedef struct MobyFlashParams MobyFlashParams;
typedef void (*CameraUpdateFn)(float *, float *, int, void *);

extern Moby *D_L23_0020C574;                /* the kudzu eye */
extern const float D_L23_00243A28[];        /* health left at the end of each stage */
extern const VEC3 D_L23_00243A38;           /* camera offset of the death scene */
extern const Range D_L23_00243A48;
extern SoundHandle D_L23_003405C0;
extern SoundHandle D_L23_003405C8;
extern SoundHandle D_L23_003405D0;
extern SoundHandle D_L23_003405D8;
extern unsigned char g_skillPointTempData[];
extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern const MATRIX4 g_identityMatrix;
extern const MobyFlashParams G_MobyFlash_DefaultParams;

extern float sqrtf(float x);
extern int rand(void);
extern void KudzuHelp_AlertKudzuReflectedShot__Fv(void);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int flag, float a,
    float b, float c);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int loop, int restart, float start);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int,
                                                                       void *);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, CameraUpdateFn update, void *arg);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
                                                           const MobyFlashParams *params, int b);

/* A random number from 0 to 1. */
#define RANDOM() ((float)rand() * (1.0f / 2147483648.0f))

static __inline__ float RandomInRange(const Range *range)
{
    float min = range->min;
    float size = range->max - min;

    return min + size * RANDOM();
}

static __inline__ void SetVector(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SubVectors(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 0.00000095367431640625f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Takes a point from the space of a matrix to the world. */
static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *v)
{
    AddScaled(out, (const VEC3 *)&m->row[3], (const VEC3 *)&m->row[0], v->x);
    AddScaled(out, out, (const VEC3 *)&m->row[1], v->y);
    AddScaled(out, out, (const VEC3 *)&m->row[2], v->z);
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *m)
{
    out->row[2].x = m->row[2].x;
    out->row[2].y = m->row[2].y;
    out->row[2].z = m->row[2].z;
    out->row[2].w = m->row[2].w;
    out->row[0].x = m->row[0].x;
    out->row[0].y = m->row[0].y;
    out->row[0].z = m->row[0].z;
    out->row[0].w = m->row[0].w;
    out->row[1].x = m->row[1].x;
    out->row[1].y = m->row[1].y;
    out->row[1].z = m->row[1].z;
    out->row[1].w = m->row[1].w;
    out->row[3].x = m->row[3].x;
    out->row[3].y = m->row[3].y;
    out->row[3].z = m->row[3].z;
    out->row[3].w = m->row[3].w;
}

static __inline__ Pushable *GetPushable(const Moby *moby)
{
    return (moby->type->info->flags & 0x8000) ? moby->state : 0;
}

/* Whether a moby is the kind of shot that stuns the eye. */
static __inline__ int IsStunShot(const Moby *moby)
{
    return moby != 0 && moby->type->id == 0xA3B41E8A;
}

static __inline__ void SetMode(Moby *moby, int mode)
{
    moby->mode = mode;
    moby->phase = 0;
    moby->timer = 0.0f;
}

int KudzuEye_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction,
    Moby *attacker)
{
    KudzuEyeParams *params = D_L23_0020C574->params;
    KudzuEyeState *state = D_L23_0020C574->state;
    float health;
    float lost;

    if (attacker != 0) {
        VEC3 push;

        if (direction != 0 && attacker->type->category == 9) {
            Pushable *target;

            CopyVector(&push, (const VEC3 *)direction);
            push.y += 1.0f;
            Normalize(&push);
            target = GetPushable(attacker);
            if (target != 0)
                target->vtable->push((char *)target + target->vtable->pushOffset, attacker, &push,
                                     0, 0);
            return 5;
        }
        if (attacker->type->category == 1)
            return -1;
        if (self->mode != 0) {
            if (attacker->type->id == 0xA05EB178) {
                VEC3 outward;
                VEC3 start;

                SetVector(&push, -direction->x, -direction->y, -direction->z);
                SubVectors(&outward, (const VEC3 *)pos, (const VEC3 *)&self->matrix.row[3]);
                Normalize(&outward);
                AddScaled(&start, (const VEC3 *)pos, &outward, 0.2f);
                CopyVector(&state->shotStart, &start);
                CopyVector(&state->shotDirection, &outward);
                state->flags |= 2;
                KudzuHelp_AlertKudzuReflectedShot__Fv();
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L23_003405D8, (const VEC3 *)pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                return 5;
            }
        } else {
            return 0;
        }
    }
    if (self->mode == 0 || self->mode == 4)
        return 0;

    if (IsStunShot(attacker)) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L23_003405C8, (const VEC3 *)&self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    } else {
        if (g_skillPointTempData[0xD] >= 1 && g_skillPointTempData[0xD] <= 0x3F)
            g_skillPointTempData[0xD] = 0x80;
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L23_003405C0, (const VEC3 *)&self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }

    health = ENEMYSTATS_GetHealth__FUiUib(0x611FBB6B, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    lost = damage / health;
    state->healthScale -= lost;
    if (state->healthScale < 0.0f)
        state->healthScale = 0.0f;
    state->recentDamage += lost;
    if (state->recentDamage >= 0.15f) {
        state->recentDamage = 0.0f;
        SetMode(self, 4);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    }

    if (state->healthScale <= D_L23_00243A28[state->stage]) {
        state->stage++;
        if (state->stage >= 3) {
            if (g_skillPointTempData[0xD] >= 1 && g_skillPointTempData[0xD] <= 0x3F) {
                HUD_oneLiner__FPCcUi(0, 0x765);
                GLOBAL_SetFlagBit__FUiUcUc(0x1E, 0xFF, 0);
                g_skillPointTempData[0xD] = 0x40;
            }
            SetActiveState__12StateMachineP5State(&g_pActivePlayer->machine,
                                                  &g_pActivePlayer->scriptedState);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, &params->links[2]->matrix);
            CopyMatrix(&state->camera, &g_identityMatrix);
            TransformPoint((VEC3 *)&state->camera.row[3], &self->matrix, &D_L23_00243A38);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &state->camera);
            MOBY_SnapMobyAnim__FP4MobyUif(self, 3, 0.0f);
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L23_003405D0, (const VEC3 *)&self->matrix.row[3], 1.0f, 1.0f, 1, 1.0f, 1.0f,
                1.0f);
            SetMode(self, 6);
            return 3;
        }
        SetMode(self, 1);
    } else if (attacker->type->id == 0xA3B41E8A) {
        D_L23_0020C574->mode = 5;
        D_L23_0020C574->timer = 1.0f;
        state->unk_198 = RandomInRange(&D_L23_00243A48);
        MOBY_SnapMobyAnim__FP4MobyUif(self, 3, 0.0f);
        self->mixer->speed = 5.0f;
        self->phase = 0;
        state->unk_18C = 0.0f;
    }
    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
    return 2;
}
