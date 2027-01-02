/* Countess_MatchAnim__Fv -- 324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the Countess animation that answers the player's current one and
 * places her in front of Clank.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct AnimTranslator {
    char pad_00[0x60];
    unsigned char active; /* 0x60 */
    char pad_61[7];
} AnimTranslator;

typedef struct CountessState {
    int effects;               /* 0x00 */
    AnimTranslator translator; /* 0x04 */
    MATRIX4 matrix;            /* 0x6C */
    int matchedAnim;           /* 0xAC */
    int jointsAnim;            /* 0xB0 */
    int pendingAnim;           /* 0xB4 */
    VEC3 direction;            /* 0xB8 */
    float fadeTime;            /* 0xC4 */
    unsigned char unk_C8;      /* 0xC8 */
} CountessState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x58 - 0x3C];
    CountessState *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward; /* 0x020 */
    char pad_02C[0x260 - 0x2C];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct MobyPointer {
    Moby *moby;
} MobyPointer;

extern PLAYER *g_pActivePlayer;
extern MobyPointer D_L07_0025AF5C;
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void Countess_SetInFrontOfClank__Fv(void);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ int IsMatched(const CountessState *state, const int *anim)
{
    return state->matchedAnim == *anim;
}

int Countess_MatchAnim__Fv(void)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby = D_L07_0025AF5C.moby;
    CountessState *state = moby->state;
    int anim;

    if (moby == 0) {
        return 0;
    }
    anim = MOBY_GetMobyAnim__FPC4Moby(player->moby);
    if (IsMatched(state, &anim)) {
        return 0;
    }
    if ((unsigned int)(anim - 0x4F) >= 0x1B) {
        return 0;
    }

    MOBY_SnapMobyAnim__FP4MobyUif(moby, MOBY_GetMobyAnim__FPC4Moby(player->moby) - 0x4F,
        1.0f / 25.0f);
    state->matchedAnim = anim;
    anim = MOBY_GetMobyAnim__FPC4Moby(player->moby) - 0x4F;
    Countess_SetInFrontOfClank__Fv();
    if (anim != 0) {
        if (anim != 4) {
            AddScaled(&D_L07_0025AF5C.moby->pos, &player->forward, 0.27f);
        } else {
            AddScaled(&D_L07_0025AF5C.moby->pos, &player->forward, 0.1f);
        }
    }
    AnimTranslator_Stop__FP14AnimTranslator(&state->translator);
    AnimTranslator_Start__FP14AnimTranslatorb(&state->translator, 1);
    return 1;
}
