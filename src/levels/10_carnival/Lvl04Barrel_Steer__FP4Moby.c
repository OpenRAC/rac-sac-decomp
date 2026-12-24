/* Lvl04Barrel_Steer__FP4Moby -- 1292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the barrel along its curve, or straight on once the curve has ended,
 * keeps it on the floor and stops it where the floor drops or rises too far.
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

typedef struct Curve Curve;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[8];
    unsigned short flags;                       /* 0x0C */
    unsigned char kind;                         /* 0x0E */
    unsigned char grid;                         /* 0x0F */
    const Moby *owner;                          /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct BarrelState {
    WorldGridTransientLink link;    /* 0x00 */
    const Curve *curve;             /* 0x18 */
    Trigger *trigger;               /* 0x1C */
    MATRIX4 matrix;                 /* 0x20, without the roll */
    char pad_60[0xC];
    VEC3 lookAt;                    /* 0x6C */
    float turnSpeed;                /* 0x78 */
    float turnAngle;                /* 0x7C */
    float speed;                    /* 0x80 */
    float distance;                 /* 0x84 */
    unsigned char point;            /* 0x88 */
    int sound;                      /* 0x8C */
} BarrelState;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    BarrelState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
};

typedef struct SpringParams SpringParams;

extern const VEC3 G_UpVector;
extern const SpringParams D_L10_002AECF0;
extern float sqrtf(float x);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *position, VEC3 *ahead, const Curve *curve, unsigned char *point, float speed, float lead, int flat, VEC3 *direction, float *distance, int stopAtEnd);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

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

/* Makes the axes unit length and perpendicular again, keeping forward. */
static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->forward);
    Cross(&m->right, &m->up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void AddScaled(VEC4 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void CopyAxes(MATRIX4 *out, const MATRIX4 *in)
{
    CopyRow(&out->forward, &in->forward);
    CopyRow(&out->up, &in->up);
    CopyRow(&out->right, &in->right);
}

/* The barrel hides from collision while it looks for the floor under it. */
static __inline__ void ClampToFloor(Moby *moby, WorldGridTransientLink *link)
{
    link->flags |= 8;
    GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 3.0f, 0, 1);
    link->flags &= ~8;
}

void Lvl04Barrel_Steer__FP4Moby(Moby *self)
{
    BarrelState *state = self->state;
    float height;
    float drop;

    AddScaled(&self->matrix.pos, &G_UpVector, -0.88f);
    CopyAxes(&self->matrix, &state->matrix);
    height = self->matrix.pos.y;
    if (self->mode == 1) {
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&self->matrix.pos, &state->lookAt, state->curve,
                &state->point, state->speed, 1.2f, 1, 0, 0, 1)) {
            self->mode = 2;
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&self->matrix, &state->turnSpeed, &state->turnAngle,
            &state->lookAt, &D_L10_002AECF0);
        Orthonormalize(&self->matrix);
        state->distance += state->speed;
    } else if (self->mode == 2) {
        AddScaled(&self->matrix.pos, (const VEC3 *)&self->matrix.forward, state->speed);
        state->distance += state->speed;
    }
    CopyAxes(&state->matrix, &self->matrix);
    ClampToFloor(self, &state->link);
    drop = self->matrix.pos.y - height;
    if (drop > 1.0f || drop < -1.0f) {
        self->matrix.pos.y = height;
        self->mode = 3;
    }
    AddScaled(&self->matrix.pos, &G_UpVector, 0.88f);
}
