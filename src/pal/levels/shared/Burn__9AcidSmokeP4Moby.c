/* Burn__9AcidSmokeP4Moby -- 1752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits acid smoke from the bone the effect sits on: dust at a point of the bone until the
 * effect fades, and two kinds of smoke at random points around it.
 * The retail code computes a drift velocity and draws two random numbers that it never uses.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct DUST_Config {
    float size0, size1;             /* 0x00 */
    float start0, start1;           /* 0x08 */
    float unk_10[6];                /* 0x10 */
    unsigned int color;             /* 0x28 */
    float unk_2C[3];                /* 0x2C */
} DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0, radius1;         /* 0x0C */
    float height0, height1;         /* 0x14 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct AcidSmoke {
    char pad_00[0xC];
    float dustTime;                 /* 0x0C */
    float smokeTime;                /* 0x10 */
    float fumeTime;                 /* 0x14 */
    unsigned int fadeTime;          /* 0x18 */
    unsigned int bone;              /* 0x1C */
    VEC3 offset;                    /* 0x20 */
    Moby *moby;                     /* 0x2C */
    unsigned int duration;          /* 0x30 */
} AcidSmoke;

extern const VEC3 G_UpVector;
extern int D_L07_0025C548;
extern int D_L07_0025C54C;
extern int D_L07_0025C550;
extern const DUST_Config D_L07_0029ADD0;
extern const DUST_Config D_L07_0029AE08;
extern const DUST_Config D_L07_0029AE40;

extern int rand(void);
extern float floorf(float x);
extern const MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern const MATRIX4 *ANIM_GetParentBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int flag);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void ScaleAxis(VEC3 *out, const VEC3 *axis, float scale)
{
    out->x = scale * axis->x;
    out->y = scale * axis->y;
    out->z = scale * axis->z;
}

static __inline__ void AddTo(VEC4 *v, const VEC4 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC4 *axis, float scale)
{
    v->x += axis->x * scale;
    v->y += axis->y * scale;
    v->z += axis->z * scale;
}

/* Moves a point along the axes of a matrix: forward, right and up. */
static __inline__ void Displace(VEC3 *v, const MATRIX4 *m, float forward, float right, float up)
{
    AddScaled(v, &m->forward, forward);
    AddScaled(v, &m->right, right);
    AddScaled(v, &m->up, up);
}

static __inline__ float RandomUpTo(float high)
{
    return rand() * 4.65661287e-10f * high;
}

static __inline__ float RandomRange(float low, float span)
{
    return rand() * 4.65661287e-10f * span + low;
}

static __inline__ int RandomBelow(int count)
{
    return rand() % count;
}

static __inline__ void SetCenter(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Emits the whole particles due at `rate` per update when there are more than
 * `minimum`, and keeps the fraction left in `start`. */
static __inline__ void EmitDust(int system, const DUST_SphereEmitter *emitter, float *start, float rate, float minimum)
{
    float step = 1.0f / rate;
    float old = *start;
    float time = old + rate;
    float count = floorf(time);

    if (count > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - old) * step, step);
        *start = time - count;
    } else {
        *start = time;
    }
}

void Burn__9AcidSmokeP4Moby(AcidSmoke *self, Moby *moby)
{
    const MATRIX4 *matrix = ANIM_GetBoneMatrix__FPC4MobyUib(moby, self->bone, 0);
    const MATRIX4 *parent = ANIM_GetParentBoneMatrix__FPC4MobyUib(moby, self->bone, 0);
    VEC4 pos;
    VEC4 drift;
    DUST_SphereEmitter emitter;
    float radius = 0.08f;

    pos.w = 1.0f;
    Subtract(&pos, &matrix->pos, &parent->pos);
    Scale((VEC3 *)&pos, (VEC3 *)&pos, RandomUpTo(0.25f));
    AddTo(&pos, &parent->pos);
    Displace((VEC3 *)&pos, matrix, self->offset.x, self->offset.y, self->offset.z);
    VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&pos, &moby->matrix, &pos);
    ScaleAxis((VEC3 *)&drift, &G_UpVector, RandomRange(0.8f * (1.0f / 25.0f), 0.8f * (1.0f / 25.0f)));
    Displace((VEC3 *)&drift, &moby->matrix, self->offset.x, self->offset.y, self->offset.z);
    rand();
    emitter.height1 = 0.3f;
    emitter.height0 = -0.3f;
    SetCenter(&emitter.center, pos.x, pos.y, pos.z);
    emitter.radius0 = radius;
    emitter.radius1 = 0.1f;
    emitter.config = &D_L07_0029ADD0;
    if (self->duration > self->fadeTime)
        EmitDust(D_L07_0025C548, &emitter, &self->dustTime, 0.95f, 0.0f);
    RandomBelow(25);
    {
        VEC4 smoke = {
            pos.x + RandomRange(-0.05f, 0.1f),
            pos.y + RandomRange(-0.05f, 0.1f),
            pos.z + RandomRange(-0.05f, 0.1f)
        };

        emitter.config = &D_L07_0029AE08;
        SetCenter(&emitter.center, smoke.x, smoke.y, smoke.z);
        EmitDust(D_L07_0025C54C, &emitter, &self->smokeTime, 0.47f, 0.0f);
        {
            VEC4 fume = {
                pos.x + RandomRange(-0.05f, 0.1f),
                pos.y + RandomRange(-0.05f, 0.1f),
                pos.z + RandomRange(-0.05f, 0.1f)
            };

            emitter.config = &D_L07_0029AE40;
            SetCenter(&emitter.center, fume.x, fume.y, fume.z);
            EmitDust(D_L07_0025C550, &emitter, &self->fumeTime, 0.95f, 0.0f);
        }
    }
}
