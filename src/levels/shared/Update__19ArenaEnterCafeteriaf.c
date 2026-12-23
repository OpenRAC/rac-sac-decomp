/* Update__19ArenaEnterCafeteriaf -- 1568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an enemy's entrance into the cafeteria: it walks along a curve, is
 * sucked up a tube, appears at the exit facing the player and falls down.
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

typedef struct Curve Curve;
typedef struct AnimData AnimData;

typedef struct SpringParams {
    float unk_00[4];
} SpringParams;

typedef struct EntranceParams {
    Curve *curve;               /* 0x00 */
    struct Moby *top;           /* 0x04 */
} EntranceParams;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    char pad_40[0x14];
    EntranceParams *params;     /* 0x54 */
    char pad_58[0xC];
    int flags;                  /* 0x64 */
} Moby;

typedef struct EnterData {
    VEC3 target;                /* 0x00 */
    float turnSpeed;            /* 0x0C */
    float turnAngle;            /* 0x10 */
    float timer;                /* 0x14 */
    float speed;                /* 0x18 */
    unsigned char step;         /* 0x1C */
    unsigned char done;         /* 0x1D */
    unsigned char reachedEnd;   /* 0x1E */
    unsigned char curveIndex;   /* 0x1F */
} EnterData;

typedef struct ArenaBehavior {
    char pad_00[0xC];
    EnterData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} ArenaBehavior;

typedef struct ArenaEnterCafeteria {
    int unk_00;
    ArenaBehavior *behavior;    /* 0x04 */
    char pad_08[8];
    AnimData **anims;           /* 0x10 */
    char pad_14[0xC];
    Moby *entrance;             /* 0x20 */
    Moby *exit;                 /* 0x24 */
} ArenaEnterCafeteria;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;
extern const SpringParams D_L03_002D9000;
extern int rand(void);
extern float sqrtf(float x);
extern int GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *index, float speed, unsigned char *reachedEnd, float radius, int b, VEC3 *move, float *height, int c);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaEnterCafeteria *self, const AnimData *anim, int restart, int loop, float time);
extern void CountdownTimer__13ArenaBehaviorPff(ArenaEnterCafeteria *self, float *timer, float elapsed);
extern void Update__13ArenaBehaviorf(ArenaEnterCafeteria *self, float elapsed);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask, Moby *filter);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetDirection(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *dst, const VEC3 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.53674316e-07f) {
        return;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Normalizes a vector, or takes another one when it is too short. */
static __inline__ void NormalizeOr(VEC3 *v, const VEC3 *fallback)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.53674316e-07f) {
        Copy(v, fallback);
    } else {
        len = sqrtf(len2);
        inv = 1.0f / len;
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    }
}

/* Builds an upright matrix around a forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *forward, const VEC3 *up)
{
    SetDirection(&m->row[2], forward);
    Cross((VEC3 *)&m->row[0], up, (const VEC3 *)&m->row[2]);
    m->row[0].w = 0.0f;
    Normalize((VEC3 *)&m->row[0]);
    Cross((VEC3 *)&m->row[1], (const VEC3 *)&m->row[2], (const VEC3 *)&m->row[0]);
    m->row[1].w = 0.0f;
}

static __inline__ float RandRange(float min, float range)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range + min;
}

void Update__19ArenaEnterCafeteriaf(ArenaEnterCafeteria *self, float elapsed)
{
    EnterData *data = self->behavior->data;
    Moby *moby = self->behavior->moby;

    switch (data->step) {
    case 0: {
        const Curve *curve = self->entrance->params->curve;

        if (GU_FollowCurveSmoothToEnd__FP4VEC4P4VEC3PC5CurvePUcfPbfbT1PfT7(&moby->matrix.row[3], &data->target,
                curve, &data->curveIndex, 0.4f, &data->reachedEnd, 1.1f, 1, 0, 0, 1)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[2], 0, 1, 0.0f);
            data->step = 1;
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &data->turnSpeed, &data->turnAngle,
            &data->target, &D_L03_002D9000);
        break;
    }
    case 1: {
        Moby *top = self->entrance->params->top;

        data->speed += 0.02f;
        if (data->speed > 0.7f)
            data->speed = 0.7f;
        AddScaled((VEC3 *)&moby->matrix.row[3], &G_UpVector, data->speed);
        if (moby->matrix.row[3].y >= top->matrix.row[3].y) {
            moby->flags |= 0x20;
            data->speed = 0.0f;
            data->timer = RandRange(0.0f, 0.0f);
            data->step = 2;
        }
        break;
    }
    case 2:
        CountdownTimer__13ArenaBehaviorPff(self, &data->timer, elapsed);
        if (data->timer <= 0.0f) {
            Moby *exit;
            VEC3 direction;

            data->timer = 0.0f;
            exit = self->exit;
            Copy((VEC3 *)&moby->matrix.row[3], (const VEC3 *)&exit->matrix.row[3]);
            Subtract(&direction, ENEMYTARGET_GetTargetPos__FUi(0), (const VEC3 *)&moby->matrix.row[3]);
            direction.y = 0.0f;
            NormalizeOr(&direction, (const VEC3 *)&exit->matrix.row[2]);
            BuildBasis(&moby->matrix, &direction, &G_UpVector);
            moby->flags &= ~0x20;
            data->step = 3;
        }
        break;
    case 3: {
        CollSurfaceInfo surface;
        float distance;

        data->speed += 0.03f;
        if (data->speed > 0.4f)
            data->speed = 0.4f;
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
                &distance, &surface, (VEC3 *)&moby->matrix.row[3], data->speed, 0x838, 0, moby)) {
            AddScaled((VEC3 *)&moby->matrix.row[3], &G_UpVector, -distance);
            data->step = 4;
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[3], 0, 1, 0.0f);
        } else {
            AddScaled((VEC3 *)&moby->matrix.row[3], &G_UpVector, -data->speed);
        }
        break;
    }
    case 4:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->done = 1;
        }
        break;
    }
    Update__13ArenaBehaviorf(self, elapsed);
}
