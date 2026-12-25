/* ZillaBotRadar_Update__FP4Mobyf -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the radar by its rotation, slowing down over the last two turns, and stops
 * it when the rotation is done.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct RadarState {
    char pad_00[0x8];
    float rotation;                 /* 0x08 */
    float speed;                    /* 0x0C */
} RadarState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    RadarState *state;              /* 0x58 */
    char pad_5C[0x14];
    float turned;                   /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *m, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void NormalizeAxes(MATRIX4 *m)
{
    Normalize(&m->right);
    Normalize(&m->up);
    Normalize(&m->forward);
}

void ZillaBotRadar_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    RadarState *state = self->state;

    if (self->mode == 1) {
        MATRIX3 rotation;
        float step = state->speed;
        float left = state->rotation - self->turned;

        if (left < 12.566371f) {
            step = (step - 0.1f) * (left * (1.0f / 12.566371f)) + 0.1f;
        }
        if (left < step) {
            self->mode = 0;
            step = left;
        }
        VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, step);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
        NormalizeAxes(&self->matrix);
        self->turned += step;
    }
}
