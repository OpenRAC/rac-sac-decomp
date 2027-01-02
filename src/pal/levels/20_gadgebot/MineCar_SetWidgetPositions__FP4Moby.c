/* MineCar_SetWidgetPositions__FP4Moby -- 1736 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places the wheel, the two switches and their levers on the mine car, and tilts each
 * lever by how far its switch has been held.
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

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    struct MineCarParams *params; /* 0x54 */
    struct MineCarState *state; /* 0x58 */
} Moby;

typedef struct MineCarParams {
    Moby *wheel;                /* 0x00 */
    Moby *widgets[2];           /* 0x04 */
    void *path;                 /* 0x0C */
    Moby *levers[2];            /* 0x10 */
} MineCarParams;

typedef struct MineCarState {
    char pad_00[0x2C];
    float leverPos[2];          /* 0x2C */
} MineCarState;

extern const VEC3 D_L20_0023EBB8;
extern const VEC3 D_L20_0023EBC8[2];
extern const VEC3 D_L20_0023EBE0[2];

extern float sqrtf(float x);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC4 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->y + dir->y * s;
    out->z = a->z + dir->z * s;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Puts a moby at an offset given in the axes of another one. */
static __inline__ void PlaceAt(MATRIX4 *m, const MATRIX4 *base, const VEC3 *offset)
{
    AddScaled(&m->pos, &base->pos, &base->right, offset->x);
    AddScaled(&m->pos, &m->pos, &base->up, offset->y);
    AddScaled(&m->pos, &m->pos, &base->forward, offset->z);
}

static __inline__ void CopyAxes(MATRIX4 *m, const MATRIX4 *base)
{
    Copy(&m->right, &base->right);
    Copy(&m->up, &base->up);
    Copy(&m->forward, &base->forward);
}

static __inline__ void ClampMax(float *v, float max)
{
    if (*v > max) {
        *v = max;
    }
}

static __inline__ void ClampMin(float *v, float min)
{
    if (*v < min) {
        *v = min;
    }
}

static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

void MineCar_SetWidgetPositions__FP4Moby(Moby *self)
{
    MineCarParams *params = self->params;
    MineCarState *state = self->state;
    Moby *wheel = params->wheel;
    unsigned int i;

    PlaceAt(&wheel->matrix, &self->matrix, &D_L20_0023EBB8);
    Copy(&wheel->matrix.right, &self->matrix.right);
    Cross(&wheel->matrix.forward, &wheel->matrix.right, &wheel->matrix.up);
    Normalize(&wheel->matrix.forward);
    Cross(&wheel->matrix.up, &wheel->matrix.forward, &wheel->matrix.right);
    Normalize(&wheel->matrix.right);
    MOBY_Moved__FP4Moby(params->wheel);

    for (i = 0; i < 2; i++) {
        Moby *widget = params->widgets[i];
        Moby *lever;
        MATRIX3 rotation;
        float angle;
        float up;
        float down;

        PlaceAt(&widget->matrix, &self->matrix, &D_L20_0023EBC8[i]);
        CopyAxes(&widget->matrix, &self->matrix);
        lever = params->levers[i];
        CopyAxes(&lever->matrix, &self->matrix);

        if (GadgetBotWidgetShared_IsActive__FP4Moby(params->widgets[i])) {
            state->leverPos[i] += 1.0f / (0.5f * 25.0f);
            ClampMax(&state->leverPos[i], 1.0f);
        } else {
            state->leverPos[i] -= 1.0f / (0.5f * 25.0f);
            ClampMin(&state->leverPos[i], 0.0f);
        }

        up = 0.3f;
        down = 0.0f;
        angle = Lerp(&up, &down, state->leverPos[i]);
        if ((i & 1) == 0) {
            angle = -angle;
        }
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &self->matrix.right, angle);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&lever->matrix, &lever->matrix, &rotation);
        PlaceAt(&lever->matrix, &self->matrix, &D_L20_0023EBE0[i]);
        MOBY_Moved__FP4Moby(params->widgets[i]);
        MOBY_Moved__FP4Moby(params->levers[i]);
    }
}
