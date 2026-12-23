/* SLIDE_UpdateSubstates__FP7RATCHET -- 3296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the ratchet along the slide curve and throws sand behind it, then
 * eases it to a stop past the end of the curve and leaves the slide state.
 * The ratchet's basis is copied to its moby every frame.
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

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float distance;                 /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;             /* 0x04 */
    char pad_08[8];
    float length;                   /* 0x10 */
    unsigned short count;           /* 0x14 */
} Curve;

typedef struct SlideSettings {
    char pad_00[0x14];
    Curve *curve;                   /* 0x14 */
    char pad_18[0x10];
    float speed;                    /* 0x28 */
} SlideSettings;

typedef struct Matrix {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} Matrix;

typedef struct Moby {
    Matrix matrix;                  /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    SlideSettings *params;          /* 0x54 */
} Moby;

typedef struct SlideGlobals {
    VEC3 target;                    /* 0x00 */
    char pad_0C[4];
    int segment;                    /* 0x10 */
    float segmentOfs;               /* 0x14 */
    float distance;                 /* 0x18 */
    float wanted;                   /* 0x1C */
    VEC3 velocity;                  /* 0x20 */
    Moby *moby;                     /* 0x2C */
} SlideGlobals;

typedef struct RATCHET {
    Matrix matrix;                  /* 0x000 */
    char pad_040[0xB8];
    VEC4 dir;                       /* 0x0F8 */
    VEC4 wantedDir;                 /* 0x108 */
    VEC3 dirVelocity;               /* 0x118 */
    char pad_124[0xB0];
    float field_1D4;                /* 0x1D4 */
    float field_1D8;                /* 0x1D8 */
    float field_1DC;                /* 0x1DC */
    char pad_1E0[0x80];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int field_3BC;                  /* 0x3BC */
    char pad_3C0[0x6F6];
    short state;                    /* 0xAB6 */
    char pad_AB8[2];
    unsigned short substate;        /* 0xABA */
} RATCHET;

typedef struct DUST_Config DUST_Config;

typedef struct DUST_ConeEmitter {
    VEC3 right;                     /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 axis;                      /* 0x18 */
    VEC3 center;                    /* 0x24 */
    float cosine;                   /* 0x30 */
    float radius0;                  /* 0x34 */
    float radius1;                  /* 0x38 */
    const DUST_Config *config;      /* 0x3C */
    VEC3 velocity;                  /* 0x40 */
    float spread;                   /* 0x4C */
} DUST_ConeEmitter;

extern SlideGlobals D_L03_003DDE38;
extern const DUST_Config D_L03_002D8BD8;
extern int G_slideSandDustSystem;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void SLIDE_HandleCamera__FP7RATCHET(RATCHET *self);
extern void SLIDE_StopSound__FP7RATCHET(RATCHET *self);
extern int GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(VEC3 *out, const Curve *curve, float wanted, float *distance,
    int *segment, float *segmentOfs, int loop);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void GU_AccelDescel2__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *e, int wanted, float age, float step);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void CopyMatrix(Matrix *out, const Matrix *a)
{
    out->forward.x = a->forward.x;
    out->forward.y = a->forward.y;
    out->forward.z = a->forward.z;
    out->forward.w = a->forward.w;
    out->right.x = a->right.x;
    out->right.y = a->right.y;
    out->right.z = a->right.z;
    out->right.w = a->right.w;
    out->up.x = a->up.x;
    out->up.y = a->up.y;
    out->up.z = a->up.z;
    out->up.w = a->up.w;
    out->pos.x = a->pos.x;
    out->pos.y = a->pos.y;
    out->pos.z = a->pos.z;
    out->pos.w = a->pos.w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float scale)
{
    out->x = a->x * scale;
    out->y = a->y * scale;
    out->z = a->z * scale;
}

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Combine(VEC3 *out, const VEC3 *a, float scaleA, const VEC3 *b, float scaleB)
{
    float ax = a->x * scaleA;
    float ay = a->y * scaleA;
    float az = a->z * scaleA;
    float bx = b->x * scaleB;
    float by = b->y * scaleB;
    float bz = b->z * scaleB;

    out->x = ax + bx;
    out->y = ay + by;
    out->z = az + bz;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length;
    float scale;

    length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float square;
    float length;
    float scale;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

/* Writes v scaled to the wanted length, unless v is too short. */
static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float wanted)
{
    float square;
    float length;
    float scale;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(square);
    scale = wanted / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Writes the direction of v, or the fallback when v is too short. */
static __inline__ void DirectionOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square;
    float length;
    float scale;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 9.5367431640625e-07f) {
        Copy(out, fallback);
    } else {
        length = sqrtf(square);
        scale = 1.0f / length;
        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

void SLIDE_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    SlideSettings *settings = D_L03_003DDE38.moby->params;
    Curve *curve = settings->curve;
    CurvePoint *points = curve->points;

    if (self->substate == 1) {
        SLIDE_HandleCamera__FP7RATCHET(self);
        {
            VEC4 oldPos;
            VEC4 pathPos;
            VEC4 dir;
            int result;
            float left;

            Copy((VEC3 *)&oldPos, (VEC3 *)&self->matrix.pos);
            D_L03_003DDE38.wanted += settings->speed;
            result = GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b((VEC3 *)&pathPos, curve, D_L03_003DDE38.wanted,
                &D_L03_003DDE38.distance, &D_L03_003DDE38.segment, &D_L03_003DDE38.segmentOfs, 0);
            left = curve->length - D_L03_003DDE38.distance;
            if (result == 3 || left < 6.0f) {
                self->substate = 2;
                self->wantedDir.y = 0.0f;
                Scale((VEC3 *)&dir, (VEC3 *)&self->dir, 6.0f);
                Add(&D_L03_003DDE38.target, (VEC3 *)&self->matrix.pos, (VEC3 *)&dir);
                D_L03_003DDE38.target.y = points[curve->count - 1].pos.y;
                SLIDE_StopSound__FP7RATCHET(self);
            } else {
                int segment;

                GU_AccelDescel__FPffT0fff(&self->matrix.pos.x, pathPos.x, &D_L03_003DDE38.velocity.x, 0.1f, 0.2f, 0.4f);
                GU_AccelDescel__FPffT0fff(&self->matrix.pos.y, pathPos.y, &D_L03_003DDE38.velocity.y, 0.1f, 0.2f, 0.4f);
                GU_AccelDescel__FPffT0fff(&self->matrix.pos.z, pathPos.z, &D_L03_003DDE38.velocity.z, 0.1f, 0.2f, 0.4f);
                segment = D_L03_003DDE38.segment;
                if (result == 1) {
                    Sub((VEC3 *)&dir, &points[segment - 1].pos, &points[segment].pos);
                    SetLength((VEC3 *)&self->wantedDir, (VEC3 *)&dir, 1.0f);
                } else {
                    Sub((VEC3 *)&dir, &points[segment + 1].pos, &points[segment].pos);
                    SetLength((VEC3 *)&self->wantedDir, (VEC3 *)&dir, 1.0f);
                }
                GU_AccelDescel2__FPffT0fff(&self->dir.x, self->wantedDir.x, &self->dirVelocity.x, 0.1f, 0.2f, 0.4f);
                GU_AccelDescel2__FPffT0fff(&self->dir.y, self->wantedDir.y, &self->dirVelocity.y, 0.1f, 0.2f, 0.4f);
                GU_AccelDescel2__FPffT0fff(&self->dir.z, self->wantedDir.z, &self->dirVelocity.z, 0.1f, 0.2f, 0.4f);
                {
                    VEC4 right;
                    VEC4 up;

                    self->dir.w = 0.0f;
                    NormalizeSafe((VEC3 *)&self->dir);
                    Cross((VEC3 *)&right, &G_UpVector, (VEC3 *)&self->dir);
                    NormalizeSafe((VEC3 *)&right);
                    right.w = 0.0f;
                    Cross((VEC3 *)&up, (VEC3 *)&self->dir, (VEC3 *)&right);
                    up.w = 0.0f;
                    Copy4(&self->matrix.forward, &self->dir);
                    Copy4(&self->matrix.right, &right);
                    Copy4(&self->matrix.up, &up);
                }
            }
            if (D_L03_003DDE38.moby->phase == 1) {
                VEC4 up;
                DUST_ConeEmitter emitter;

                Sub(&emitter.velocity, (VEC3 *)&self->matrix.pos, (VEC3 *)&oldPos);
                DirectionOr((VEC3 *)&dir, &emitter.velocity, (VEC3 *)&self->matrix.forward);
                Negate((VEC3 *)&dir);
                Copy(&emitter.center, (VEC3 *)&self->matrix.pos);
                Cross(&emitter.right, &G_UpVector, (VEC3 *)&dir);
                Normalize(&emitter.right);
                Cross((VEC3 *)&up, (VEC3 *)&dir, &emitter.right);
                Combine(&emitter.axis, (VEC3 *)&dir, 0.866025388f, (VEC3 *)&up, 0.5f);
                Combine(&emitter.up, (VEC3 *)&up, 0.866025388f, (VEC3 *)&dir, -0.5f);
                emitter.radius0 = 0.0f;
                emitter.config = &D_L03_002D8BD8;
                emitter.radius1 = 0.5f;
                emitter.cosine = 0.866025388f;
                emitter.spread = 0.0f;
                EmitParticles__FiPC16DUST_ConeEmitteriff(G_slideSandDustSystem, &emitter, 5, 0.0f, 0.0f);
            }
        }
    }
    if (self->substate == 2) {
        GU_AccelDescel__FPffT0fff(&self->matrix.pos.x, D_L03_003DDE38.target.x, &D_L03_003DDE38.velocity.x, 0.05f, 0.2f, 0.4f);
        GU_AccelDescel__FPffT0fff(&self->matrix.pos.y, D_L03_003DDE38.target.y, &D_L03_003DDE38.velocity.y, 0.05f, 0.2f, 0.4f);
        GU_AccelDescel__FPffT0fff(&self->matrix.pos.z, D_L03_003DDE38.target.z, &D_L03_003DDE38.velocity.z, 0.05f, 0.2f, 0.4f);
        GU_AccelDescel2__FPffT0fff(&self->dir.x, self->wantedDir.x, &self->dirVelocity.x, 0.1f, 0.2f, 0.4f);
        GU_AccelDescel2__FPffT0fff(&self->dir.y, self->wantedDir.y, &self->dirVelocity.y, 0.1f, 0.2f, 0.4f);
        GU_AccelDescel2__FPffT0fff(&self->dir.z, self->wantedDir.z, &self->dirVelocity.z, 0.1f, 0.2f, 0.4f);
        {
            VEC4 right;
            VEC4 up;

            self->dir.w = 0.0f;
            NormalizeSafe((VEC3 *)&self->dir);
            Cross((VEC3 *)&right, &G_UpVector, (VEC3 *)&self->dir);
            NormalizeSafe((VEC3 *)&right);
            right.w = 0.0f;
            Cross((VEC3 *)&up, (VEC3 *)&self->dir, (VEC3 *)&right);
            up.w = 0.0f;
            Copy4(&self->matrix.forward, &self->dir);
            Copy4(&self->matrix.right, &right);
            Copy4(&self->matrix.up, &up);
        }
        if (fabsf(D_L03_003DDE38.velocity.x) < 0.01f && fabsf(D_L03_003DDE38.velocity.y) < 0.01f
            && fabsf(D_L03_003DDE38.velocity.z) < 0.01f) {
            self->state = 0;
            self->field_3BC = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.4f, 0, 1, 0.0f);
            self->field_1D8 = self->field_1D4 = self->matrix.pos.y;
            self->field_1DC = 0.0f;
        }
    }
    CopyMatrix(&self->moby->matrix, &self->matrix);
}
