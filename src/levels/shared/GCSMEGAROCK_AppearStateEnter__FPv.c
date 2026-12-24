/* GCSMEGAROCK_AppearStateEnter__FPv -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enter handler of the appear state: prepares the patrol path, aims the actor from its
 * start point to its end point, derives the travel rate and the ease terms from the
 * configured speed and acceleration, places it at the start and sets its wiggle motor going.
 * The object is viewed through two pointers, as the actor and as the state's own data; the
 * retail also keeps its address twice.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSMAXI_AppearStateEnter__FPv.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 x;
    Vec3 y;
    Vec3 z;
} Mat3;

typedef struct {
    Mat3 axes;
    Vec3 pos;
} Mat43;

typedef struct {
    char pad00[0x14];
    float speed;                /* 0x014 */
    float accel;                /* 0x018 */
    char pad1C[0x14C];
    char preset[4];             /* 0x168 */
} Cfg;

/* The part of an actor that every state uses its own way. */
typedef struct {
    char pad00[0x0C];
    float time;                 /* 0x00C */
    float rate;                 /* 0x010 */
    float split;                /* 0x014 */
    float inv_split;            /* 0x018 */
    float inv_rest;             /* 0x01C */
    Vec3 delta;                 /* 0x020 */
    unsigned char done;         /* 0x02C */
    char pad2D[3];
    float bias;                 /* 0x030 */
    float scale;                /* 0x034 */
} AppearState;

typedef struct {
    char pad00[0x1A8];
    Mat3 basis;                 /* 0x1A8 */
    Vec3 origin;                /* 0x1CC */
    char pad1D8[0x90];
    char ring[0x114];           /* 0x268 */
    Vec3 p0;                    /* 0x37C */
    Vec3 p1;                    /* 0x388 */
    char pad394[0x210];
    Cfg *cfg;                   /* 0x5A4 */
    char pad5A8[0x3C4];
    float fade;                 /* 0x96C */
} Obj;

extern Mat43 D_L24_003A3078;
extern float sqrtf(float x);

extern void GCSMEGAROCK_PatrolStateEnter__FPv(void *object);
extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *pa, float *pb, float dist, float lim, float acc);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(Mat3 *dst, Mat3 *src);
extern int *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *ring, void (*callback)(void *out, void *entry, float scale));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(int *entry, char *preset);
extern void GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float scale);

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *a)
{
    d->x = a->x;
    d->y = a->y;
    d->z = a->z;
}

static __inline__ void Set3(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ float Length3(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void NormalizeOr(Vec3 *d, const Vec3 *v, const Vec3 *def)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (len2 < 9.5367431640625e-07f) {
        Set3(d, def->x, def->y, def->z);
    } else {
        float inv = 1.0f / sqrtf(len2);

        Set3(d, inv * v->x, inv * v->y, inv * v->z);
    }
}

static __inline__ void MakeBasis(Mat3 *m, Vec3 *d, Mat3 *axes)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->x, &m->y, d, &axes->y, &axes->x);
}

static __inline__ void Ease(float *scale, float *bias, float t)
{
    float k = 1.0f / (1.0f - t);

    *scale = k;
    *bias = -t * k;
}

void GCSMEGAROCK_AppearStateEnter__FPv(void *object)
{
    Obj *o = object;
    AppearState *state = object;
    Cfg *cfg;
    Vec3 v;
    Vec3 d;
    Mat3 m;
    float r0;
    float r1;
    float r2;
    float rate;
    float scale;
    float bias;
    float lim;
    float acc;
    float dist;
    Mat3 *axes;

    GCSMEGAROCK_PatrolStateEnter__FPv(o);
    cfg = o->cfg;
    axes = &D_L24_003A3078.axes;
    Sub3(&v, &o->p1, &o->p0);
    NormalizeOr(&d, &v, &axes->z);
    lim = cfg->speed;
    acc = cfg->accel;
    dist = Length3(&v);
    MU_FitSCurveTail__FPfN20fff(&r0, &r1, &r2, dist, lim, acc);
    rate = 1.0f / r1;
    Ease(&scale, &bias, (r1 - 30.0f) * rate);
    MakeBasis(&m, &d, axes);
    Set3(&m.z, d.x, d.y, d.z);
    state->inv_split = 1.0f / r2;
    state->rate = rate;
    state->split = r2;
    state->time = 0.0f;
    state->inv_rest = 1.0f / (2.0f - r2);
    state->delta = v;
    state->bias = bias;
    state->scale = scale;
    state->done = 0;
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&o->basis, &m);
    Copy3(&o->origin, &o->p0);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(o->ring, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf), cfg->preset);
    o->fade = 1.0f;
}
