/* TieOrbiter_Update__FP4Mobyf -- 732 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the linked tie on its orbit: advances the spin, orbit and bob angles,
 * then rebuilds the matrix of the tie around the position of the object.
 *
 * The original code clears the whole offset vector, then overwrites its height;
 * the other two parts are never read. The source keeps this.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct OrbitParams {
    MATRIX4 *tie;               /* 0x00 */
    float radius;               /* 0x04 */
    float orbitSpeed;           /* 0x08 */
    float spinSpeed;            /* 0x0C */
    float bobHeight;            /* 0x10 */
} OrbitParams;

typedef struct OrbitState {
    float spin;                 /* 0x00 */
    float orbit;                /* 0x04 */
    float bob;                  /* 0x08 */
    float bobSpeed;             /* 0x0C */
} OrbitState;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    OrbitParams *params;        /* 0x54 */
    OrbitState *state;          /* 0x58 */
} Moby;

#define PI 3.1415927f

extern float sinf(float x);
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(MATRIX4 *m, float x, float y, float z, float angle);

static __inline__ float WrapAngle(float *angle, float min, float max)
{
    float value = *angle;

    if (value < min) {
        value = *angle = max - (min - value);
    } else if (value > max) {
        value = *angle = min + (value - max);
    }
    return value;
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

static __inline__ VEC3 *Position(MATRIX4 *m)
{
    return (VEC3 *)&m->row[3];
}

static __inline__ void Clear(VEC3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

void TieOrbiter_Update__FP4Mobyf(Moby *self, float dt)
{
    OrbitParams *params = self->params;
    OrbitState *state = self->state;

    state->spin += params->spinSpeed;
    state->orbit += params->orbitSpeed;
    WrapAngle(&state->spin, -PI, PI);
    WrapAngle(&state->orbit, -PI, PI);
    CopyMatrix(params->tie, &self->matrix);
    Clear(Position(params->tie));
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(params->tie, self->matrix.row[1].x, self->matrix.row[1].y, self->matrix.row[1].z, state->spin);
    AddScaled(Position(params->tie), (VEC3 *)&self->matrix.row[0], params->radius);
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(params->tie, self->matrix.row[1].x, self->matrix.row[1].y, self->matrix.row[1].z, state->orbit);
    Add(Position(params->tie), Position(&self->matrix));
    {
        VEC3 offset = { 0.0f, 0.0f, 0.0f };

        offset.y = sinf(state->bob) * params->bobHeight;
        state->bob += state->bobSpeed;
        WrapAngle(&state->bob, -PI, PI);
        params->tie->row[3].y += offset.y;
    }
}
