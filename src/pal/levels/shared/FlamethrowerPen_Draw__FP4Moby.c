/* FlamethrowerPen_Draw__FP4Moby -- 8260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the flame thrower pen while it fires: the dripping fire and the flashes
 * at the nozzle, a chain of joints that trails behind the nozzle, the flames
 * and glows along that chain and, for the upgraded pen, scorch marks on level
 * ground below its end.
 *
 * The chain starts at the nozzle plus an offset along it that is scaled by
 * zero, so the scaled offset has no effect.
 * The camera's update flag is tested twice in a row: once to see whether there
 * is a camera matrix and once to fetch it.
 * The answer of the ground test passes through three small functions, and two
 * of them test it again. No instruction is left of that; the order of the
 * saved addresses in the stack frame shows it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct MATRIX43 {
    float m[3][4];                  /* 0x00 */
} __attribute__((aligned(16))) MATRIX43;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float rightW;
    VEC3 up;                        /* 0x10 */
    float upW;
    VEC3 fwd;                       /* 0x20 */
    float fwdW;
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

#define JOINT_COUNT 5
#define PEN_GADGET 15
#define PEN_MODE_FIRING 0x18

typedef struct PenVars {
    char pad_00[8];
    MATRIX4 nozzle;                 /* 0x08 */
    VEC3 joint[JOINT_COUNT];        /* 0x48 */
    QUAT turn[JOINT_COUNT];         /* 0x84 */
    char pad_D4[0x18];
    unsigned char resetChain;       /* 0xEC */
    int scorchDelay;                /* 0xF0 */
    float flamePhase[JOINT_COUNT];  /* 0xF4 */
    float smokePhase[JOINT_COUNT];  /* 0x108 */
    float sparkPhase[JOINT_COUNT];  /* 0x11C */
} PenVars;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PenVars *vars;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;                      /* 0x5C */
} GadgetData;

typedef struct PLAYER {
    char pad_00[0x1EC];
    VEC3 up;                        /* 0x1EC */
} PLAYER;

typedef struct WorldGrid {
    char pad_00[0xC];
    float minY;                     /* 0x0C */
} WorldGrid;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    int unk_0C;
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct DRIPPYFIRE_Config DRIPPYFIRE_Config;

typedef struct DRIPPYFIRE_ID {
    unsigned int fire;
    unsigned int smoke;
} DRIPPYFIRE_ID;

typedef struct DRIPPYFIRE_ConeEmitter {
    MATRIX3 basis;                  /* 0x00 */
    VEC3 center;                    /* 0x24 */
    float cosMin;                   /* 0x30 */
    float radius0;                  /* 0x34 */
    float radius1;                  /* 0x38 */
    const DRIPPYFIRE_Config *config; /* 0x3C */
    VEC3 drift;                     /* 0x40 */
    const MATRIX4 *parent;          /* 0x4C */
} DRIPPYFIRE_ConeEmitter;

typedef struct DUST_Config {
    float size[4];                  /* 0x00 */
    float unk_10[10];
} DUST_Config;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                       /* 0x00 */
    float unk_0C;                   /* 0x0C */
    float radius;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
    float unk_18;                   /* 0x18 */
    const DUST_Config *config;      /* 0x1C */
} DUST_SphereEmitter;

typedef struct DECAL_CSRampEmitter {
    const void *config;             /* 0x00 */
    const void *volume;             /* 0x04 */
    const VEC3 *position;           /* 0x08 */
    const VEC3 *side;               /* 0x0C */
    const VEC3 *direction;          /* 0x10 */
    const Moby *moby;               /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct Bool8 {
    unsigned char value;
} Bool8;

extern DRIPPYFIRE_ConeEmitter g_ftDFemitter;
extern DUST_SphereEmitter flameEmitter;
extern unsigned int g_ftGlowMat1;
extern unsigned int g_ftFlashMat1;
extern unsigned int g_ftFlashMat2;
extern unsigned int g_ftFlashMat3;
extern unsigned int g_ftFlashMat4;
extern float D_L01_0026B704;        /* distance between two joints */
extern float D_L01_0026B708;        /* size of the flames */
extern float D_L01_0026B770;        /* dripping fire not emitted yet */
extern DRIPPYFIRE_ID D_L01_0026B778;
extern int D_L01_0026B780;
extern int D_L01_0026B784;
extern float D_L01_0026B7A8;
extern int D_L01_0026B7AC;
extern DECAL_CSRampEmitter D_L01_0026B870;
extern const DRIPPYFIRE_Config D_L01_002ABC10;
extern const DUST_Config D_L01_002ABC40;
extern const DUST_Config D_L01_002ABC78;
extern const DUST_Config D_L01_002ABCB0;
extern const DUST_Config D_L01_002ABCE8;
extern const DUST_Config D_L01_002ABD20;
extern const DUST_Config D_L01_002ABD58;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;
extern WorldGrid G_dynaGrid[];
extern VEC3 G_AtVector;
extern VEC3 G_LeftVector;
extern PLAYER *g_pActivePlayer;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *up, const VEC3 *forward, const VEC3 *upHint, const VEC3 *leftHint);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(MATRIX43 *out, const MATRIX4 *m, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *out, const MATRIX3 *m);
extern void Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(VEC3 *out, const QUAT *q, const VEC3 *v);
extern void Quat_Slerp__FP4QUATPC4QUATT1f(QUAT *out, const QUAT *a, const QUAT *b, float t);
extern struct DrawObj *DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int bothSides);
extern void EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff(unsigned long id, const DRIPPYFIRE_ConeEmitter *emitter, float *pending, float age, float step);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float age, float step);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count, float age, float step);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *from, float length, int mask, int flags);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return RandomUnit() * range + low;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Add(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *d, float s)
{
    v->x += d->x * s;
    v->y += d->y * s;
    v->z += d->z * s;
}

static __inline__ void Along(VEC3 *out, const VEC3 *a, const VEC3 *d, float s)
{
    out->x = a->x + d->x * s;
    out->y = a->y + d->y * s;
    out->z = a->z + d->z * s;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float inv = 1.0f / sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = inv * in->x;
    out->y = inv * in->y;
    out->z = inv * in->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        float scale = length / sqrtf(square);

        Scale(v, scale);
    }
}

static __inline__ VEC3 *Row(MATRIX3 *m, int i)
{
    return &m->row[i];
}

/* Makes the rows unit vectors at right angles, keeping the last one's direction. */
static __inline__ void Orthonormalize(MATRIX3 *m)
{
    MATRIX3 unit;

    Normalize(Row(&unit, 0), &m->row[0]);
    Normalize(Row(&unit, 1), &m->row[1]);
    Normalize(Row(&unit, 2), &m->row[2]);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&m->row[0], &m->row[1], &unit.row[2], &unit.row[1], &unit.row[0]);
    Copy(&m->row[2], &unit.row[2]);
}

static __inline__ void SwapRows(VEC3 *a, VEC3 *b)
{
    VEC3 old = *a;

    *a = *b;
    *b = old;
}

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *phase, float rate, float step, float threshold)
{
    float prev = *phase;
    float total = prev + rate;
    float count = floorf(total);

    if (count > threshold) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - prev) * step, step);
        *phase = total - count;
    } else {
        *phase = total;
    }
}

/* The identifier as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackId(DRIPPYFIRE_ID id)
{
    return ((unsigned long)id.smoke << 32) | id.fire;
}

static __inline__ int IsHidden(unsigned int flags)
{
    return !(flags & 1);
}

static __inline__ unsigned char IsInactive(const Moby *moby)
{
    unsigned int flags = moby->flags;
    Bool8 inactive;

    inactive.value = 0;
    if ((flags & 0x2E) || IsHidden(flags))
        inactive.value = 1;
    return inactive.value;
}

static __inline__ unsigned char CanCarryDecal(const Moby *moby)
{
    unsigned int flags = moby->type->collision->flags;
    Bool8 result;

    result.value = 0;
    if (!IsInactive(moby) && !(flags & 0x22))
        result.value = 1;
    return result.value;
}

/* Tests the world straight below a point. */
static __inline__ unsigned char CollideDown(float *distance, CollSurfaceInfo *info, const VEC3 *from, float length, int mask)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, info, from, length, mask, 0);
}

/* The same down to the lowest point of the level. */
static __inline__ unsigned char CollideDownToFloor(float *distance, CollSurfaceInfo *info, const VEC3 *from, int mask)
{
    return CollideDown(distance, info, from, from->y - G_dynaGrid[0].minY, mask) != 0;
}

/* Distance from a point down to the ground, if there is any. */
static __inline__ unsigned char FindGround(float *distance, CollSurfaceInfo *info, const VEC3 *from)
{
    return CollideDownToFloor(distance, info, from, 0x38) != 0;
}

/* The size of a flame grows along the chain. */
#define FLAME_SIZE(joint, t) (D_L01_0026B708 * ((joint) + (t) + 1.0f))

#define EMIT_FLAMES(t, rate, upgraded, basic, system, phase, perFrame) \
    { \
        t = RandomUnit(); \
        Lerp(&flameEmitter.pos, &vars->joint[section], &vars->joint[section + 1], t); \
        config = *(GADGET_IsTransformed__FUi(PEN_GADGET) ? &upgraded : &basic); \
        flameEmitter.config = &config; \
        config.size[3] *= FLAME_SIZE(section, t); \
        config.size[2] *= FLAME_SIZE(section, t); \
        config.size[1] *= FLAME_SIZE(section, t); \
        config.size[0] *= FLAME_SIZE(section, t); \
        flameEmitter.radius = FLAME_SIZE(section, t) * D_L01_0026B7A8; \
        rate = perFrame; \
        EmitAtRate(system, &flameEmitter, &vars->phase[section], rate, 1.0f / (perFrame), 0.0f); \
    }

#define SCORCH_RADIUS 0.825f

/* A corner of the scorch mark, along the level's two horizontal axes. */
#define SET_CORNER(op1, op2) \
    { \
        float x = end.x op1 G_AtVector.x * SCORCH_RADIUS; \
        float y = end.y op1 G_AtVector.y * SCORCH_RADIUS; \
        float z = end.z op1 G_AtVector.z * SCORCH_RADIUS; \
        corner.x = x op2 G_LeftVector.x * SCORCH_RADIUS; \
        corner.y = y op2 G_LeftVector.y * SCORCH_RADIUS; \
        corner.z = z op2 G_LeftVector.z * SCORCH_RADIUS; \
    }

void FlamethrowerPen_Draw__FP4Moby(Moby *self)
{
    PenVars *vars;
    GadgetData *gadget;
    const MATRIX4 *camera;
    unsigned int i;
    unsigned int section;
    unsigned int joint;
    float travelled;
    float half;
    float width;
    float height;
    float distance;
    float cornerDistance;
    float flameT;
    float smokeT;
    float sparkT;
    float flameRate;
    float smokeRate;
    float sparkRate;
    const unsigned int *material;
    unsigned int segment;
    unsigned int card;
    int delay;
    float facing;

    if (!(self->flags & 1))
        return;
    vars = self->vars;
    gadget = GADGET_GetData__FUi(PEN_GADGET);
    {
        MATRIX4 *nozzle = &vars->nozzle;

        if (self->mode != PEN_MODE_FIRING)
            return;

        if (gadget->level != 0) {
            g_ftDFemitter.radius1 = 0.0f;
            g_ftDFemitter.radius0 = 0.0f;
            VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&g_ftDFemitter.basis, nozzle);
            SwapRows(&g_ftDFemitter.basis.row[2], &g_ftDFemitter.basis.row[1]);
            Copy(&g_ftDFemitter.center, &vars->nozzle.pos);
            AddScaled(&g_ftDFemitter.center, &vars->nozzle.up, 0.05f);
            g_ftDFemitter.config = &D_L01_002ABC10;
            g_ftDFemitter.parent = 0;
            Set(&g_ftDFemitter.drift, 0.0f, 0.0f, 0.0f);
            D_L01_0026B770 += 0.25f;
            EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff(PackId(D_L01_0026B778), &g_ftDFemitter, &D_L01_0026B770, 0.0f, 0.0f);
        }

        {
            if (CameraMatrix()) {
                camera = CameraMatrix();
            } else {
                camera = &g_identityMatrix;
            }
            {
                VEC3 pos;
                VEC3 toCamera;

                Sub(&toCamera, &camera->pos, &nozzle->pos);
                Normalize(&toCamera, &toCamera);
                Along(&pos, &nozzle->pos, &nozzle->up, 0.2f);
                AddScaled(&pos, &toCamera, 0.1f);
                DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&pos, g_ftFlashMat1, 0.3f, 0.3f, 0x80FFFFFF, RandomFloat(-3.1415927f, 3.1415927f), 1);
                Along(&pos, &nozzle->pos, &nozzle->up, 0.4f);
                AddScaled(&pos, &toCamera, 0.1f);
                DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&pos, g_ftFlashMat2, 0.3f, 0.3f, 0x804080FF, RandomFloat(-3.1415927f, 3.1415927f), 1);
                Along(&pos, &nozzle->pos, &nozzle->up, 0.22f);
                AddScaled(&pos, &toCamera, 0.1f);
                DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&pos, g_ftFlashMat3, 0.15f, 0.15f, 0x6F77FFFF, RandomFloat(-3.1415927f, 3.1415927f), 1);
                Along(&pos, &nozzle->pos, &nozzle->up, 0.18f);
                AddScaled(&pos, &toCamera, 0.1f);
                DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&pos, g_ftFlashMat4, 0.1f, 0.1f, 0x4FFFFFFF, RandomFloat(-3.1415927f, 3.1415927f), 1);

                if (vars->resetChain) {
                    Copy(&pos, &nozzle->pos);
                    AddScaled(&pos, &nozzle->up, 0.0f);
                    for (segment = 0; segment < JOINT_COUNT; segment++) {
                        MATRIX3 basis;

                        Copy(&basis.row[2], &nozzle->up);
                        Copy(&basis.row[1], &nozzle->right);
                        Copy(&basis.row[0], &nozzle->fwd);
                        Orthonormalize(&basis);
                        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&vars->turn[segment], &basis);
                        {
                            VEC3 link;

                            Copy(&link, &nozzle->up);
                            AddScaled(&link, &basis.row[2], D_L01_0026B704);
                            Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&link, &vars->turn[segment], &link);
                            Add(&pos, &link);
                        }
                        Copy(&vars->joint[segment], &pos);
                    }
                    vars->resetChain = 0;
                }
            }
        }

        {
            {
                VEC3 pos;
                MATRIX3 basis;
                VEC3 lag;
                VEC3 link;

                Copy(&pos, &nozzle->pos);
                AddScaled(&pos, &nozzle->up, 0.0f);
                Copy(&basis.row[2], &nozzle->up);
                Copy(&basis.row[1], &nozzle->right);
                Copy(&basis.row[0], &nozzle->fwd);
                Sub(&lag, &vars->joint[0], &pos);
                AddScaled(&basis.row[2], &lag, 3.0f);
                Orthonormalize(&basis);
                Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&vars->turn[0], &basis);
                Copy(&vars->joint[0], &pos);
                link = (VEC3) { 0.0f, 0.0f, D_L01_0026B704 };
                Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&link, &vars->turn[0], &link);
                for (i = 1; i < JOINT_COUNT; i++) {
                    VEC3 next;

                    next = (VEC3) { 0.0f, 0.0f, D_L01_0026B704 };
                    Quat_TransformVector__FP4VEC3PC4QUATPC4VEC3(&next, &vars->turn[i], &next);
                    Quat_Slerp__FP4QUATPC4QUATT1f(&vars->turn[i], &vars->turn[i - 1], &vars->turn[i], 0.4f);
                    Add(&pos, &next);
                    Copy(&vars->joint[i], &pos);
                }
            }
        }

        for (section = 0; section < JOINT_COUNT - 1; section++) {
            DUST_Config config;

            EMIT_FLAMES(flameT, flameRate, D_L01_002ABC78, D_L01_002ABC40, D_L01_0026B780, flamePhase, 3.0f)
            EMIT_FLAMES(smokeT, smokeRate, D_L01_002ABCE8, D_L01_002ABCB0, D_L01_0026B784, smokePhase, 2.0f)
            EMIT_FLAMES(sparkT, sparkRate, D_L01_002ABD58, D_L01_002ABD20, D_L01_0026B784, sparkPhase, 0.25f)
        }

        {
            VEC3 step;
            VEC3 pos;

            joint = 0;
            Sub(&step, &vars->joint[1], &vars->joint[0]);
            SetLength(&step, 0.15f);
            Copy(&pos, &vars->joint[0]);
            travelled = 0.0f;
            for (card = 0; card < 5; card++) {
                material = &g_ftGlowMat1;

                Add(&pos, &step);
                half = D_L01_0026B708 * 0.5f;
                width = card * half + half;
                height = D_L01_0026B708 * 0.5f * (card + 1.0f);
                travelled += 0.15f;
                DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&pos, *material, width, height, 0x5090AAFF, RandomFloat(-3.1415927f, 3.1415927f), 1);
                if (travelled > D_L01_0026B704) {
                    travelled -= D_L01_0026B704;
                    joint++;
                    Sub(&step, &vars->joint[joint + 1], &vars->joint[joint]);
                    Normalize(&step, &step);
                    Copy(&pos, &vars->joint[joint]);
                    AddScaled(&pos, &step, travelled);
                    Scale(&step, 0.15f);
                }
            }

            if (GADGET_IsTransformed__FUi(PEN_GADGET)) {
                delay = vars->scorchDelay;
                if (delay < 0) {
                    VEC3 end;
                    VEC3 corner;
                    VEC3 side;
                    VEC3 direction;
                    CollSurfaceInfo ground;
                    CollSurfaceInfo cornerGround;

                    vars->scorchDelay = 2;
                    Copy(&end, &vars->joint[JOINT_COUNT - 1]);
                    GU_ClampToFloor__FP4VEC3fPfb(&end, 2.0f, 0, 1);
                    end.y += 0.05f;
                    distance = 0.0f;
                    cornerDistance = 0.0f;
                    if (!FindGround(&distance, &ground, &end))
                        return;
                    SET_CORNER(+, +)
                    if (!FindGround(&cornerDistance, &cornerGround, &corner) || cornerDistance > 1.5f)
                        return;
                    SET_CORNER(+, -)
                    if (!FindGround(&cornerDistance, &cornerGround, &corner) || cornerDistance > 1.5f)
                        return;
                    SET_CORNER(-, +)
                    if (!FindGround(&cornerDistance, &cornerGround, &corner) || cornerDistance > 1.5f)
                        return;
                    SET_CORNER(-, -)
                    if (!FindGround(&cornerDistance, &cornerGround, &corner) || cornerDistance > 1.5f)
                        return;
                    AddScaled(&end, &ground.normal, 0.05f);
                    facing = Dot(&ground.normal, &g_pActivePlayer->up);
                    if (facing > 0.95f && distance < 1.5f) {
                        Cross(&side, &G_AtVector, &ground.normal);
                        Cross(&direction, &ground.normal, &side);
                        if (ground.type == 2 && CanCarryDecal(ground.moby)) {
                            MATRIX43 inverse;

                            VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX425HintUniformOrthogonalEnum(&inverse, &ground.moby->matrix, 0);
                            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&end, &inverse, &end);
                            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&side, &inverse, &side);
                            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, &inverse, &direction);
                            D_L01_0026B870.moby = ground.moby;
                        } else {
                            D_L01_0026B870.moby = 0;
                        }
                        D_L01_0026B870.position = &end;
                        D_L01_0026B870.direction = &direction;
                        D_L01_0026B870.side = &side;
                        EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L01_0026B7AC, &D_L01_0026B870, 3, 0.0f, 0.0f);
                    }
                } else {
                    vars->scorchDelay = delay - 1;
                }
            }
        }
    }
}
