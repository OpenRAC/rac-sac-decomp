/* Update__8HatThrowf -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle animation of the throw once the first one has ended. In
 * phase 0 it turns the thrower towards the player: the player's position in
 * the thrower's space gives the heading, which becomes a quaternion.
 * The time step passed in is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct QUAT {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct ThrowerState {
    char pad_000[0x120];
    int anim;                       /* 0x120 */
    char pad_124[0x50];
    QUAT heading;                   /* 0x174 */
} ThrowerState;

typedef struct Moby {
    float matrix[12];               /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    ThrowerState *state;            /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateOwner;

typedef struct HatThrow {
    int unk_00;
    StateOwner *owner;              /* 0x04 */
} HatThrow;

extern Moby *g_pActivePlayer;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(MATRIX43 *out,
                                                                        const void *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m,
                                                       const VEC3 *v);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(v, fallback);
    } else {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

void Update__8HatThrowf(HatThrow *self, float dt)
{
    Moby *moby = self->owner->moby;
    ThrowerState *state = moby->state;

    if (state->anim == 9 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        moby->state->anim = 10;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.15f, 0, 1, 0.0f);
    }
    if (moby->phase == 0) {
        MATRIX43 inverse;
        MATRIX3 basis;

        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX419HintOrthonormalEnum(&inverse, moby, 0);
        VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&basis.row[0], &inverse, &g_pActivePlayer->pos);
        basis.row[0].y = basis.row[0].x;
        basis.row[0].x = basis.row[0].z;
        basis.row[0].z = 0.0f;
        NormalizeOr(&basis.row[0], &G_LeftVector);
        Copy(&basis.row[2], &G_AtVector);
        Cross(&basis.row[1], &basis.row[2], &basis.row[0]);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->heading, &basis);
    }
}
