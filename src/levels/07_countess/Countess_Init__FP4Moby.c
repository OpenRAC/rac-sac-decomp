/* Countess_Init__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the Countess: callbacks, animation translator, start matrix and
 * draw settings.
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

struct Moby;

typedef struct ApeInstance {
    char pad_00[0xC5];
    unsigned char unk_C5; /* 0xC5 */
} ApeInstance;

typedef struct MobyAnim {
    ApeInstance *instance; /* 0x00 */
    char pad_04[0xB0 - 0x04];
    void (*postAnim)(struct Moby *moby);     /* 0xB0 */
    void (*modifyJoints)(struct Moby *moby); /* 0xB4 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[8];
    MobyAnim *anim; /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    CountessState *state; /* 0x58 */
    char pad_5C[8];
    int flags; /* 0x64 */
    char pad_68[0x74 - 0x68];
    unsigned short drawFlags; /* 0x74 */
    char pad_76[2];
    unsigned int field_78 : 16; /* 0x78 */
    unsigned int field_7A : 4;
    unsigned int field_7A_4 : 12;
} Moby;

typedef struct MobyPointer {
    Moby *moby;
} MobyPointer;

extern MobyPointer gCountess;
extern MobyPointer D_L07_0025AF5C;
extern unsigned char D_L07_0025AF64;
extern const VEC3 G_AtVector;
extern void Countess_PostAnimCallback__FP4Moby(Moby *moby);
extern void Countess_ModifyJointsCallback__FP4Moby(Moby *moby);
extern void AnimTranslator_Init__FP14AnimTranslatori(AnimTranslator *translator, int flags);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);

static __inline__ void SetUnkC5(ApeInstance *self, int value)
{
    self->unk_C5 = value;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

int Countess_Init__FP4Moby(Moby *moby)
{
    CountessState *state;

    gCountess.moby = moby;
    state = moby->state;
    state->effects = 0;
    moby->anim->postAnim = Countess_PostAnimCallback__FP4Moby;
    D_L07_0025AF5C.moby = moby;
    state->unk_C8 = 1;
    state->matchedAnim = -1;
    state->jointsAnim = -1;
    state->pendingAnim = -1;
    Copy(&state->direction, &G_AtVector);
    moby->flags |= 0x40000;
    AnimTranslator_Init__FP14AnimTranslatori(&state->translator, 7);
    moby->anim->modifyJoints = Countess_ModifyJointsCallback__FP4Moby;
    moby->anim->postAnim = Countess_PostAnimCallback__FP4Moby;
    CopyMatrix(&state->matrix, &moby->matrix);
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 0x1B, 0.0f);
    moby->drawFlags = 0xB;
    state->fadeTime = 0.0f;
    D_L07_0025AF64 = 0;
    moby->field_7A = 3;
    if (moby->anim != 0 && moby->anim->instance != 0) {
        SetUnkC5(moby->anim->instance, 1);
    }
    return 1;
}
