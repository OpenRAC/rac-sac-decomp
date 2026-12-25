/* Waitress_PostAnimCallback__FP4Moby -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After the waitress is animated: places her tray in one hand, unless it was
 * thrown, and the drink she is handling in the other, then runs her effects.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

struct EffectCallbackManager;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    struct WaitressState *state; /* 0x58 */
} Moby;

typedef struct WaitressState {
    char pad_00[0x64];
    Moby *tray;      /* 0x64 */
    Moby *drinks[3]; /* 0x68 */
    Moby *heldDrink; /* 0x74 */
    char pad_78[0xA8];
    char effects[4]; /* 0x120 */
} WaitressState;

extern const VEC3 D_L13_0029F928;

extern float sqrtf(float x);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(MATRIX4 *out, const VEC3 *offset);

extern void VEC_ConstructRotYMat4__FP7MATRIX4f(MATRIX4 *out, float angle);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int flag2);
extern void WaitressTray_UpdateMatrix__FP4MobyPC7MATRIX4(Moby *tray, const MATRIX4 *hand);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(struct EffectCallbackManager *self, Moby *moby);

static __inline__ void Normalize(VEC4 *out, const VEC4 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* The fourth column of a rigid transform. */
static __inline__ void ResetColumnW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

void Waitress_PostAnimCallback__FP4Moby(Moby *self)
{
    WaitressState *state = self->state;
    Moby *tray = state->tray;
    MATRIX4 hand;

    if (!IsInMode(tray, 7)) {
        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &hand, 0x1C, 1, 0);
        hand.pos.y -= 0.028f;
        WaitressTray_UpdateMatrix__FP4MobyPC7MATRIX4(tray, &hand);
    }
    if (state->heldDrink != 0) {
        MATRIX4 turn;
        MATRIX4 grip;
        MATRIX4 offset;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &hand, 0x21, 1, 0);
        VEC_ConstructRotYMat4__FP7MATRIX4f(&turn, 1.57079637f);
        VEC_MakeTranslateMat__FP7MATRIX4PC4VEC3(&offset, &D_L13_0029F928);
        Normalize(&grip.forward, &hand.forward);
        Normalize(&grip.up, &hand.up);
        Normalize(&grip.right, &hand.right);
        Copy3(&grip.pos, &hand.pos);
        ResetColumnW(&grip);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->heldDrink->matrix, &turn, &grip);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->heldDrink->matrix, &offset, &state->heldDrink->matrix);
        ResetColumnW(&state->heldDrink->matrix);
    }
    PostAnimCallback__21EffectCallbackManagerP4Moby((struct EffectCallbackManager *)state->effects, self);
}
