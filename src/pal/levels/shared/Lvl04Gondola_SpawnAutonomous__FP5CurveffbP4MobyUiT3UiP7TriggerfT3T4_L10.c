/* Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4 -- 1564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a gondola at the start of a curve, facing along it, and fills in its speed,
 * scale and links. Returns the new gondola. As in the retail code, the height of the
 * direction is stored first and then overwritten with zero.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct CurvePoint {
    VEC3 pos; /* 0x00 */
    const float *speedScale; /* 0x0C */
} CurvePoint; /* 0x10 */

typedef struct Curve {
    unsigned int numPoints; /* 0x00 */
    CurvePoint *points; /* 0x04 */
} Curve;

typedef struct TransientLink {
    struct TransientLink *next; /* 0x00 */
    char pad_04[0x10];
    struct TransientLink *previous; /* 0x14 */
} TransientLink;

typedef struct GondolaState {
    TransientLink link; /* 0x00 */
    struct Trigger *trigger; /* 0x18 */
    Curve *curve; /* 0x1C */
    struct Moby *field_20; /* 0x20 */
    struct Moby *field_24; /* 0x24 */
    float maxSpeed; /* 0x28 */
    float speed; /* 0x2C */
    float targetSpeed; /* 0x30 */
    float field_34; /* 0x34 */
    float scale; /* 0x38 */
    VEC3 startPos; /* 0x3C */
    char pad_48[0x8];
    unsigned char field_50; /* 0x50 */
} GondolaState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    GondolaState *state; /* 0x58 */
    char pad_5C[0xC];
    unsigned int field_68; /* 0x68 */
    char pad_6C[0x4];
    float field_70; /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, int form);
extern void Lvl04Gondola_SetupMeshGroup__FP4Mobyb(Moby *self, int flag);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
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

/* Completes an upright matrix whose forward axis is already set. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float len2;
    float ratio;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    ratio = length / sqrtf(len2);
    v->x = v->x * ratio;
    v->y = v->y * ratio;
    v->z = v->z * ratio;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ void Unlink(TransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

Moby *Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4(
    Curve *curve, float speed, float scale, int field50, Moby *owner, unsigned int unused5,
    int unused6, unsigned int mode, struct Trigger *trigger, float field34,
    int meshFlag, Moby *other)
{
    MATRIX4 matrix;
    Moby *moby;

    Subtract(&matrix.forward, &curve->points[1].pos, &curve->points[0].pos);
    matrix.forward.y = 0.0f;
    Normalize(&matrix.forward);
    BuildBasis(&matrix, &G_UpVector);
    if (scale != 0.0f) {
        SetLength(&matrix.forward, scale);
        SetLength(&matrix.up, scale);
        SetLength(&matrix.right, scale);
    }
    if (owner != 0) {
        AddScaled(&matrix.pos, &curve->points[0].pos, &matrix.forward, scale * 20.0f);
    } else {
        Copy3((VEC3 *)&matrix.pos, &curve->points[0].pos);
    }
    SetAffine(&matrix);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xDF4130FC, 0xDF4130FC, &matrix, 0);
    if (moby != 0) {
        GondolaState *state;

        moby->mode = mode;
        if (moby->mode == 0) {
            moby->field_68 = 0xFFFFFF;
        } else {
            moby->field_70 = 1.5f * 25.0f;
        }
        Lvl04Gondola_SetupMeshGroup__FP4Mobyb(moby, meshFlag);
        state = moby->state;
        state->curve = curve;
        state->field_50 = field50;
        state->field_20 = owner;
        state->maxSpeed = speed;
        state->speed = speed;
        state->targetSpeed = speed;
        state->scale = scale;
        state->field_24 = other;
        state->trigger = trigger;
        state->field_34 = field34;
        Copy3(&state->startPos, (const VEC3 *)&matrix.pos);
        if (state->curve->points[0].speedScale != 0) {
            float speedScale = *state->curve->points[0].speedScale;
            unsigned char stopped = IsNearZero(speedScale);

            if (stopped) {
                moby->mode = 2;
            } else {
                state->targetSpeed = state->speed = speedScale * state->maxSpeed;
            }
        }
        if (!state->field_50) {
            Unlink(&state->link);
        }
    }
    return moby;
}
