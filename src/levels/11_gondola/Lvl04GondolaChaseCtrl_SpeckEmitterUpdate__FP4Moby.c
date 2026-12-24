/* Lvl04GondolaChaseCtrl_SpeckEmitterUpdate__FP4Moby -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the specks that fly past the camera during the gondola chase: they are dragged
 * by half the motion of the chase and spawn in a box fixed to the view.
 * The view pointer is tested for null right after it was chosen, as the retail code does.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];                  /* 0x00 */
} MATRIX43;

typedef struct ChaseState {
    char pad_00[0xC];
    float speckRemainder;           /* 0x0C */
    VEC3 motion;                    /* 0x10 */
} ChaseState;

typedef struct Moby {
    char pad_00[0x58];
    ChaseState *state;              /* 0x58 */
} Moby;

struct GCSPAR_StreckConfig;

typedef struct GCSPAR_StreckBoxEmitter {
    VEC3 min;                       /* 0x00 */
    VEC3 max;                       /* 0x0C */
    const MATRIX43 *matrix;         /* 0x18 */
    const struct GCSPAR_StreckConfig *config; /* 0x1C */
} GCSPAR_StreckBoxEmitter;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern VEC3 D_L11_002C6150;
extern VEC3 D_L11_002C6160;
extern VEC3 D_L11_002C6170;
extern int D_L11_002852E4;
extern const struct GCSPAR_StreckConfig D_L11_002852F0;

extern float sqrtf(float x);
extern float floorf(float x);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *motion);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int system, const GCSPAR_StreckBoxEmitter *emitter, int count, float start, float step);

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

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

/* Emits the whole particles of this frame and keeps the fraction for the next one. */
static __inline__ void EmitRate(int system, const GCSPAR_StreckBoxEmitter *emitter, float rate, float *remainder)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *remainder;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(system, emitter, (int)count, (1.0f - start) * step, step);
        *remainder = total - count;
    } else {
        *remainder = total;
    }
}

void Lvl04GondolaChaseCtrl_SpeckEmitterUpdate__FP4Moby(Moby *self)
{
    const MATRIX4 *view = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;

    if (view != 0) {
        ChaseState *state = self->state;
        VEC3 drag;
        GCSPAR_StreckBoxEmitter emitter;
        MATRIX43 matrix;
        float rate;

        Scale(&drag, &state->motion, 0.5f);
        GCSPAR_StreckSetDragMotion__FRC4VEC3(&drag);
        rate = Length(&D_L11_002C6150) * 25.0f * 0.1f;
        Subtract(&emitter.min, &D_L11_002C6170, &D_L11_002C6160);
        Add(&emitter.max, &D_L11_002C6170, &D_L11_002C6160);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&matrix, view);
        emitter.matrix = &matrix;
        emitter.config = &D_L11_002852F0;
        EmitRate(D_L11_002852E4, &emitter, rate, &state->speckRemainder);
    }
}
