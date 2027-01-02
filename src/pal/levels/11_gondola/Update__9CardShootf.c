/* Update__9CardShootf -- 1748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the state in which Jack of All Trades throws cards: steps through the
 * animations of the attack, turns him towards the place where the player will
 * be and bends his aim to one side when his move asks for it.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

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

typedef struct QUAT {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct MATRIX3 {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct GDE_Animation {
    char pad_00[0x40];
} GDE_Animation;

typedef struct AnimTable {
    GDE_Animation *animations;      /* 0x00 */
} AnimTable;

typedef struct ANIM_Instance {
    char pad_00[0x44];
    AnimTable *table;               /* 0x44 */
} ANIM_Instance;

typedef struct MobySub {
    char pad_00[0x88];
    ANIM_Instance secondary;        /* 0x88 */
} MobySub;

typedef struct ANIM_Secondary {
    char pad_00[0x4C];
} ANIM_Secondary;

typedef struct PAR_Group {
    char pad_00[0x28];
} PAR_Group;

typedef struct SpringParams SpringParams;
typedef struct PredictorConstraints PredictorConstraints;

typedef struct Predictor {
    char pad_00[0x4];
} Predictor;

typedef struct JackParams {
    char pad_00[0x8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} JackParams;

typedef struct JackState {
    char pad_000[0x120];
    int move;                       /* 0x120 */
    unsigned int anim;              /* 0x124 */
    ANIM_Secondary secondary;       /* 0x128 */
    QUAT aim;                       /* 0x174 */
} JackState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    MobySub *sub;                   /* 0x48 */
    char pad_4C[0x8];
    JackParams *params;             /* 0x54 */
    JackState *state;               /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x2C0];
    Predictor predictor;            /* 0x2FC */
    char pad_300[0x7B0];
    const PredictorConstraints *constraints; /* 0xAB0 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct CardShootData {
    char pad_00[0x14];
    PAR_Group groups[2];            /* 0x14 */
} CardShootData;

typedef struct Brain {
    char pad_00[0xC];
    CardShootData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} Brain;

typedef struct CardShoot {
    void *next;                     /* 0x00 */
    Brain *brain;                   /* 0x04 */
} CardShoot;

extern ActivePlayer g_pActivePlayer;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const SpringParams D_L11_002C5BC8;

extern float sqrtf(float x);
extern int ANIM_SecondaryHitEnd__FP4Moby(Moby *moby);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(GDE_Animation *animation, ANIM_Instance *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned int anim, float a, float b);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void Update__15JOAT_Repositionf(void *self, float deltaTime);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const Predictor *predictor, VEC2 *out, unsigned int frames, const PredictorConstraints *constraints);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(MATRIX43 *out, const void *in, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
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

static __inline__ float DotXZ(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return sqrtf(x * x + z * z);
}

/* Gives a vector the length one, or makes it the other one if it is too short. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *other)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length2 < 9.53674316e-07f) {
        Copy(v, other);
    } else {
        float inv = 1.0f / sqrtf(length2);

        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

static __inline__ void PlaySecondary(Moby *moby, unsigned int anim)
{
    MobySub *sub = moby->sub;
    JackState *state = moby->state;

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(&sub->secondary.table->animations[anim], &sub->secondary);
    ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &state->secondary, anim, 0.0f, -1.0f);
    state->anim = anim;
}

/* Swaps the axes of a local direction into the plane of the aim. */
static __inline__ void ToAimPlane(VEC3 *v)
{
    v->y = v->x;
    v->x = v->z;
    v->z = 0.0f;
}

void Update__9CardShootf(CardShoot *self, float deltaTime)
{
    Moby *moby = self->brain->moby;
    CardShootData *data = self->brain->data;
    JackState *state = moby->state;
    JackParams *params = moby->params;
    VEC2 predicted;
    float time;
    unsigned int frames;

    if (state->anim == 12 && ANIM_SecondaryHitEnd__FP4Moby(moby)) {
        PlaySecondary(moby, 14);
        moby->timer = 50.0f;
    } else if (state->anim == 14) {
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            unsigned int i;

            PlaySecondary(moby, 13);
            moby->timer = 75.0f;
            for (i = 0; i < 2; i++) {
                PAR_DestroyGroup__FP9PAR_Group(&data->groups[i]);
            }
        }
    } else if (state->anim == 13) {
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            PlaySecondary(moby, 15);
        }
    }
    Update__15JOAT_Repositionf(self, deltaTime);

    time = DistanceXZ(&moby->pos, &g_pActivePlayer.player->pos) / (12.0f * (1.0f / 25.0f));
    frames = (unsigned int)(time + 0.5f);
    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(
        &g_pActivePlayer.player->predictor, &predicted, frames, g_pActivePlayer.player->constraints);
    {
        VEC3 target = { predicted.x, moby->pos.y, predicted.y };
        VEC3 toTarget;
        MATRIX43 inverse;
        MATRIX3 basis;

        Subtract(&toTarget, &target, &moby->pos);
        if (DotXZ(&toTarget, &moby->forward) < 0.0f) {
            Copy(&target, &g_pActivePlayer.player->pos);
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
            moby, &params->turnSpeed, &params->turnAngle, &target, &D_L11_002C5BC8);
        if (state->move == 3) {
            VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(&inverse, moby, 0);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&basis.right, &inverse, &target);
            ToAimPlane(&basis.right);
            NormalizeOr(&basis.right, &G_LeftVector);
            VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(&basis.right, &basis.right, 0.52359879f);
            Copy(&basis.forward, &G_AtVector);
            Cross(&basis.up, &basis.forward, &basis.right);
            Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->aim, &basis);
        } else if (state->move == 4) {
            VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(&inverse, moby, 0);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&basis.right, &inverse, &target);
            ToAimPlane(&basis.right);
            NormalizeOr(&basis.right, &G_LeftVector);
            VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(&basis.right, &basis.right, -0.52359879f);
            Copy(&basis.forward, &G_AtVector);
            Cross(&basis.up, &basis.forward, &basis.right);
            Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->aim, &basis);
        }
    }
}
