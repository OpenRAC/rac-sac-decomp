/* CuffLinkBomb_GoToCarrierHead__FP4Moby -- 1096 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the cuff-link bomb along a curve onto its carrier's head, turning it into
 * the direction of travel and scaling it to the carrier, then starts the wait there.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX3 {
    VEC3 left, up, forward;
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 left, up, forward, pos;
} MATRIX43;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct CuffLinkBombConfig {
    char pad_00[0x1C];
    float scale;                 /* 0x1C */
} CuffLinkBombConfig;

typedef struct CuffLinkBombState {
    char pad_000[0x34];
    MATRIX4 *carrierMatrix;      /* 0x034 */
    float scale;                 /* 0x038 */
    char pad_03C[0x1C];
    QUAT targetRotation;         /* 0x058 */
    QUAT rotation;               /* 0x068 */
    float rotationSpeed;         /* 0x078 */
    char pad_07C[4];
    CuffLinkBombConfig *config;  /* 0x080 */
    char pad_084[0x8C];
    VEC3 start;                  /* 0x110 */
    VEC3 end;                    /* 0x11C */
    float carrierScale;          /* 0x128 */
    MATRIX3 basis;               /* 0x12C */
} CuffLinkBombState;

typedef struct Moby {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[5];
    unsigned char mode;          /* 0x45 */
    char pad_46[0x12];
    CuffLinkBombState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                 /* 0x70 */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *upHint,
                                                  const VEC3 *leftHint);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern void Quat_ConvertToMatrix__FP8MATRIX43PC4QUAT(MATRIX43 *out, const QUAT *q);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength,
                                                     float damping);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a, const MATRIX4 *b);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyXZ(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Scale(MATRIX43 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, m, scale, scale, scale);
}

static __inline__ void LookAt(MATRIX3 *m, const VEC3 *forward, const VEC3 *upHint, const VEC3 *leftHint)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->left, &m->up, forward, upHint, leftHint);
    Copy(&m->forward, forward);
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

static __inline__ void BezierPoint(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;

    out->x = a->x * (s * s) + b->x * 2.0f * s * t + c->x * (t * t);
    out->y = a->y * (s * s) + b->y * 2.0f * s * t + c->y * (t * t);
    out->z = a->z * (s * s) + b->z * 2.0f * s * t + c->z * (t * t);
}

static __inline__ void BezierTangent(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    out->x = a->x * (2.0f * t - 2.0f) + b->x * (2.0f - 4.0f * t) + c->x * (2.0f * t);
    out->y = a->y * (2.0f * t - 2.0f) + b->y * (2.0f - 4.0f * t) + c->y * (2.0f * t);
    out->z = a->z * (2.0f * t - 2.0f) + b->z * (2.0f - 4.0f * t) + c->z * (2.0f * t);
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Moves a scale towards its target by at most one frame's step. */
static __inline__ void StepScale(float *value, float target)
{
    if (target < *value) {
        float next = *value - 1.0f / 50.0f;
        *value = *Max(&next, &target);
    } else {
        float next = *value + 1.0f / 50.0f;
        *value = *Min(&next, &target);
    }
}

void CuffLinkBomb_GoToCarrierHead__FP4Moby(Moby *self)
{
    CuffLinkBombState *state = self->state;
    VEC3 pos;
    VEC3 control;
    VEC3 forward;
    MATRIX3 basis;
    MATRIX43 matrix;

    self->timer += 1.0f / 25.0f;
    if (self->timer >= 1.0f) {
        self->mode = 3;
        self->timer = 375.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
        return;
    }

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1) && MOBY_GetMobyAnim__FPC4Moby(self) == 1) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.125f, 0, 1, 0.0f);
    }

    CopyXZ(&control, &state->start);
    control.y = state->end.y;
    BezierPoint(&pos, &state->start, &control, &state->end, self->timer);
    BezierTangent(&forward, &state->start, &control, &state->end, self->timer);
    Normalize(&forward);

    LookAt(&basis, &forward, &state->basis.up, &state->basis.left);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&state->targetRotation, &basis);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&state->rotation, &state->rotationSpeed, &state->targetRotation, 15.0f * (1.0f / 25.0f),
                                             0.606530666f);
    Quat_ConvertToMatrix__FP8MATRIX43PC4QUAT(&matrix, &state->rotation);
    Copy(&state->basis.left, &matrix.left);
    Copy(&state->basis.up, &matrix.up);
    Copy(&state->basis.forward, &matrix.forward);

    StepScale(&state->scale, state->config->scale * 0.4f);
    Scale(&matrix, state->scale * state->carrierScale);
    Copy(&matrix.pos, &pos);
    MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&self->matrix, &matrix, state->carrierMatrix);
}
