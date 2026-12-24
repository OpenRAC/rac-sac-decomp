/* GCSMAXI_AppearStateEnter__FPv -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enter handler of the appear state: aims the actor from its start point to its
 * end point, derives the travel rate and the ease-out terms from the configured
 * speed and acceleration, places it at the start, sets its wiggle motor going
 * and activates the first turret.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10EFC0.c.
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
    char pad00[0x0C];
    float speed;
    float accel;
    char pad14[0x58 - 0x14];
    int glow[(0xCC - 0x58) / 4];
    char preset[4];
} Cfg;

typedef struct {
    char pad00[0x0C];
    float time;
    float rate;
    float split;
    float inv_split;
    float inv_rest;
    Vec3 delta;
    unsigned char done;
    char pad2D[3];
    float bias;
    float scale;
    char pad38[4];
    Mat3 basis;
    Vec3 origin;
    char pad6C[0xFC - 0x6C];
    char ring[0x20C - 0xFC];
    Vec3 p0;
    Vec3 p1;
    char pad224[0x244 - 0x224];
    char slot[0x2D4 - 0x244];
    Cfg *cfg;
    char pad2D8[0x408 - 0x2D8];
    float fade;
} Obj;

extern Mat3 D_L24_003A3078;
extern float sqrtf(float x);

extern void MU_FitSCurveTail__FPfN20fff(float *ramp, float *pa, float *pb, float dist, float lim, float acc);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);
extern void VEC_CopyMat__FP7MATRIX3PC7MATRIX3(Mat3 *dst, Mat3 *src);
extern int *GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(char *ring, void (*callback)(void *out, void *entry, float scale));
extern void GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(int *entry, char *preset);
extern void GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(char *object, int *state, int enabled);
extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(char *a, int *b, float p0, float p1);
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

void GCSMAXI_AppearStateEnter__FPv(Obj *o)
{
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
    Mat3 *axes = &D_L24_003A3078;

    cfg = o->cfg;
    Sub3(&v, &o->p1, &o->p0);
    NormalizeOr(&d, &v, &axes->z);
    lim = cfg->speed;
    acc = cfg->accel;
    dist = Length3(&v);
    MU_FitSCurveTail__FPfN20fff(&r0, &r1, &r2, dist, lim, acc);
    rate = 1.0f / r1;
    Ease(&scale, &bias, r0 * rate);
    MakeBasis(&m, &d, axes);
    Set3(&m.z, d.x, d.y, d.z);
    o->inv_split = 1.0f / r2;
    o->rate = rate;
    o->split = r2;
    o->time = 0.0f;
    o->inv_rest = 1.0f / (2.0f - r2);
    o->delta = v;
    o->bias = bias;
    o->scale = scale;
    o->done = 0;
    VEC_CopyMat__FP7MATRIX3PC7MATRIX3(&o->basis, &m);
    Copy3(&o->origin, &o->p0);
    GCSENEMY_WiggleMotorReset__FP32GCSENEMY_WiggleMotorInstanceDataPC26GCSENEMY_WiggleMotorConfig(GCSENEMY_MotorSetActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_v(o->ring, GCSENEMY_WiggleMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf), cfg->preset);
    GCSENEMY_TurretSpaz__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigb(o->slot, o->cfg->glow, 1);
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(o->slot, o->cfg->glow, 0.0f, 1.0f);
    o->fade = 1.0f;
}
