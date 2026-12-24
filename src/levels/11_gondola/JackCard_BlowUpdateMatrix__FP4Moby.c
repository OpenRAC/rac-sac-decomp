/* JackCard_BlowUpdateMatrix__FP4Moby -- 608 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a card that was blown away: turns its up and forward axes by the current
 * angle, sets it off from the centre along the forward axis and advances the angle.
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

struct Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const struct Moby *owner;       /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct CardState {
    WorldGridTransientLink link;    /* 0x00 */
    VEC3 center;                    /* 0x18 */
    VEC3 left;                      /* 0x24 */
    VEC3 up;                        /* 0x30 */
    float radius;                   /* 0x3C */
    float spinSpeed;                /* 0x40 */
    float angle;                    /* 0x44 */
    unsigned char reverse;          /* 0x48 */
} CardState;

typedef struct Moby {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    CardState *state;               /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float t)
{
    out->x = t * v->x;
    out->y = t * v->y;
    out->z = t * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

/* Sine and cosine of an angle between -pi and pi. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

void JackCard_BlowUpdateMatrix__FP4Moby(Moby *self)
{
    CardState *state = self->state;
    float sine;
    float cosine;

    SinCos(state->angle, &sine, &cosine);
    Scale((VEC3 *)&self->up, &state->up, cosine);
    AddScaled((VEC3 *)&self->up, (VEC3 *)&self->up, &state->left, sine);
    Scale((VEC3 *)&self->forward, &state->up, -sine);
    AddScaled((VEC3 *)&self->forward, (VEC3 *)&self->forward, &state->left, cosine);
    AddScaled((VEC3 *)&self->pos, &state->center, (VEC3 *)&self->forward, state->radius);
    if (state->reverse)
        Negate((VEC3 *)&self->forward);
    state->angle = WrapAngle(state->angle + state->spinSpeed);
}
