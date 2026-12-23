/* DamCow_Spawn__FPC4VEC2P5Curve -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a stampede cow at a point of the dam unless another one still stands
 * there, and gives it its curve or the edge it has to run to.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct CowState {
    char pad_00[0x18];
    Curve *curve;                   /* 0x18 */
    float endX;                     /* 0x1C */
    float lane;                     /* 0x20 */
    char pad_24[4];
    VEC3 target;                    /* 0x28 */
} CowState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CowState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

extern MobyType *D_L27_0020B738;    /* the cow's type */
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const VEC3 G_LeftVector;

extern float fabsf(float x);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid, const MATRIX4 *mtx,
                                                          unsigned int flags, void *data);
extern Moby *DamStampede_GetActive__Fv(void);
extern Curve *DamStampede_GetEndCurve__FP4Moby(Moby *stampede);

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleAxes(MATRIX4 *m, float scale)
{
    Scale(&m->right, scale);
    Scale(&m->up, scale);
    Scale(&m->forward, scale);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void DamCow_Spawn__FPC4VEC2P5Curve(const VEC2 *position, Curve *curve)
{
    MATRIX4 matrix;
    Moby *moby;
    CowState *state;
    unsigned int i;

    for (i = 0; i < D_L27_0020B738->numMobys; i++) {
        Moby *other = &D_L27_0020B738->mobys[i];

        if ((other->flags & 1) && other->matrix.pos.x <= -17.5f
            && fabsf(position->y - other->matrix.pos.z) <= 3.0f) {
            return;
        }
    }
    Negate(&matrix.right, &G_AtVector);
    Copy3(&matrix.forward, &G_LeftVector);
    Copy3(&matrix.up, &G_UpVector);
    SetAffine(&matrix);
    matrix.pos.x = position->x;
    matrix.pos.y = 5.0f;
    matrix.pos.z = position->y;
    ScaleAxes(&matrix, 5.0f);
    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020B738, 0xD9D4BCC4, &matrix, 0xFF, 0);
    if (moby == 0) {
        return;
    }
    state = moby->state;
    state->curve = curve;
    state->lane = position->y;
    if (curve != 0) {
        state->endX = curve->points[curve->count - 1].x;
        CopyPoint(&state->target, &curve->points[1]);
    } else {
        float lane;
        const Curve *end;
        unsigned int j;

        state->endX = 1000.0f;
        lane = position->y;
        end = DamStampede_GetEndCurve__FP4Moby(DamStampede_GetActive__Fv());
        for (j = 1; j < end->count; j++) {
            if (lane < end->points[j].z) {
                float distance = end->points[j].z - lane;
                float length = end->points[j].z - end->points[j - 1].z;
                float t = distance / length;

                state->endX = (end->points[j - 1].x - end->points[j].x) * t + end->points[j].x;
                return;
            }
        }
    }
}
