/* HOOKSHOT_UpdateSubstates__FP7RATCHET -- 4292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the hookshot substates: aiming and firing at the target, waiting for
 * the pull to begin, being reeled in towards the target, and swinging below it.
 * Letting go of the button launches the player and releases the gun.
 * While swinging, the original also copies, flattens and normalizes the camera's
 * forward direction without using the result, and tests the camera flag twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Ratchet;

typedef struct HookParams {
    char pad_00[0x14];
    float length;               /* 0x14 */
    char pad_18[0x1D - 0x18];
    unsigned char swings;       /* 0x1D */
} HookParams;

typedef struct GunSub {
    char pad_00[0xB0];
    void (*update)(void *moby); /* 0xB0 */
    char pad_B4[0xB8 - 0xB4];
    struct Ratchet *owner;      /* 0xB8 */
} GunSub;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x48 - 0x40];
    GunSub *sub;                /* 0x48 */
    char pad_4C[0x54 - 0x4C];
    HookParams *params;         /* 0x54 */
} Moby;

typedef struct Controls {
    VEC4 stick;                 /* 0x00 */
    char pad_10[0x14 - 0x10];
    unsigned int buttons;       /* 0x14 */
} Controls;

typedef struct Ratchet {
    char pad_000[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_040[0x80 - 0x40];
    Controls controls;          /* 0x80 */
    char pad_098[0xB0 - 0x98];
    float field_B0;             /* 0xB0 */
    char pad_0B4[0x108 - 0xB4];
    VEC4 facing;                /* 0x108 */
    char pad_118[0x134 - 0x118];
    float field_134;            /* 0x134 */
    float field_138;            /* 0x138 */
    float field_13C;            /* 0x13C */
    char pad_140[0x168 - 0x140];
    float field_168;            /* 0x168 */
    char pad_16C[0x194 - 0x16C];
    float field_194;            /* 0x194 */
    char pad_198[0x1FC - 0x198];
    VEC4 up;                    /* 0x1FC */
    char pad_20C[0x260 - 0x20C];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x344 - 0x264];
    int field_344;              /* 0x344 */
    char pad_348[0x3B4 - 0x348];
    Moby *gun;                  /* 0x3B4 */
    char pad_3B8[0xAB6 - 0x3B8];
    short nextState;            /* 0xAB6 */
    char pad_AB8[0xABA - 0xAB8];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0xAD4 - 0xABC];
    float field_AD4;            /* 0xAD4 */
    char pad_AD8[0xAE4 - 0xAD8];
    float field_AE4;            /* 0xAE4 */
    char pad_AE8[0xAEC - 0xAE8];
    float field_AEC;            /* 0xAEC */
    char pad_AF0[0xB08 - 0xAF0];
    int field_B08;              /* 0xB08 */
    char pad_B0C[0xBEC - 0xB0C];
    int pendingState;           /* 0xBEC */
    float progress;             /* 0xBF0 */
    float progressRate;         /* 0xBF4 */
    float length;               /* 0xBF8 */
    float lengthSpeed;          /* 0xBFC */
    Moby *target;               /* 0xC00 */
    float field_C04;            /* 0xC04 */
    char pad_C08[0xC0C - 0xC08];
    VEC4 start;                 /* 0xC0C */
    VEC4 velocity;              /* 0xC1C */
    VEC4 push;                  /* 0xC2C */
    unsigned char fired;        /* 0xC3C */
    unsigned char released;     /* 0xC3D */
    unsigned char pushing;      /* 0xC3E */
} Ratchet;

extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern VEC4 g_identityMatrix[4];
extern const VEC4 G_UpVector;

extern float sqrtf(float x);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void Hypershot_Fire__FP4Moby(void *moby);
extern void Hypershot_SetRefire__FP4Moby(void *moby);
extern void Hookshot_Connect__FP4Moby(Moby *moby);
extern void HOOKSHOT_UpdateParticles__FP4Moby(void *moby);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern int HOOKSHOT_DoGroundColl__FP7RATCHETPfP4VEC3(Ratchet *self, float *height, VEC4 *normal);

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddTo(VEC4 *v, const VEC4 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static __inline__ void Scale(VEC4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ float LerpF(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

static __inline__ void Lerp(VEC4 *out, const VEC4 *a, const VEC4 *b, float t)
{
    out->x = LerpF(&a->x, &b->x, t);
    out->y = LerpF(&a->y, &b->y, t);
    out->z = LerpF(&a->z, &b->z, t);
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Distance(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

/* Rescales a vector to the given length unless it is nearly zero. */
static __inline__ void SetLength(VEC4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        float current = sqrtf(square);
        float k = length / current;

        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

/* Makes a vector unit length unless it is nearly zero; returns its old length. */
static __inline__ float Normalize(VEC4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 9.5367431640625e-07f)) {
        float k;

        length = sqrtf(length);
        k = 1.0f / length;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
    return length;
}

static __inline__ void ScaleToLength(VEC4 *out, const VEC4 *v, float length)
{
    float current = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float k = length / current;

    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ const float *MinRef(const float *a, const float *b)
{
    if (*a < *b) {
        return a;
    }
    return b;
}

static __inline__ VEC4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat;
    }
    return 0;
}

static __inline__ VEC4 *CamBasis(void)
{
    if (CamMatrix() != 0) {
        return CamMatrix();
    }
    return g_identityMatrix;
}

static __inline__ void ReleaseGun(Ratchet *self)
{
    Copy4(&self->up, &G_UpVector);
    self->gun->sub->update = 0;
    Hypershot_SetRefire__FP4Moby(self->gun);
}

static __inline__ void Launch(Ratchet *self, float speed)
{
    self->nextState = 0x39;
    self->field_138 = speed;
    self->field_134 = speed;
    self->field_13C = 0.0f;
    self->field_AEC = 10.0f;
    self->field_AD4 = 0.0f;
    self->field_AE4 = 0.0f;
}

void HOOKSHOT_UpdateSubstates__FP7RATCHET(Ratchet *self)
{
    VEC4 d;
    VEC4 old;
    VEC4 accel;
    VEC4 normal;
    Controls *controls = &self->controls;

    switch (self->substate) {
    case 1:
        if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) >= 0.2f) {
            if (!self->fired) {
                Hypershot_Fire__FP4Moby(self->gun);
                self->fired = 1;
            }
            self->gun->sub->update = HOOKSHOT_UpdateParticles__FP4Moby;
            self->gun->sub->owner = self;
        }
        Sub(&self->facing, &self->target->pos, &self->pos);
        self->facing.y = 0.0f;
        Normalize(&self->facing);
        if (!(controls->buttons & 0x40) || self->field_344 != 0x16) {
            self->released = 1;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1) || self->field_C04 == 1.0f) {
            Hookshot_Connect__FP4Moby(self->target);
            if (self->released) {
                self->nextState = 0;
                self->field_B08 = 0;
                ReleaseGun(self);
            } else {
                self->length = Distance(&self->target->pos, &self->pos);
                if (self->target->params->swings) {
                    self->pendingState = 4;
                    Sub(&self->velocity, &self->target->pos, &self->pos);
                    self->velocity.y = 0.0f;
                    SetLength(&self->velocity, 0.1f);
                    self->pushing = 1;
                    ScaleToLength(&self->push, &self->velocity, 0.004f);
                } else {
                    self->pendingState = 2;
                    self->length -= 1.0f;
                    Copy4(&self->start, &self->pos);
                }
                self->lengthSpeed = 0.0f;
                self->progress = 0.0f;
                if (self->length > 3.0f) {
                    float excess = self->length - 3.0f;
                    self->progressRate = 0.4f / excess;
                } else {
                    self->progressRate = 1.0f;
                }
            }
        }
        break;
    case 2:
        Sub(&self->facing, &self->target->pos, &self->pos);
        self->facing.y = 0.0f;
        Normalize(&self->facing);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->pendingState = 3;
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) < 0.06666667f) {
            break;
        }
        /* fall through */
    case 3:
        if (!(controls->buttons & 0x40) || self->field_344 != 0x16) {
            self->released = 1;
        }
        Sub(&self->facing, &self->target->pos, &self->pos);
        self->facing.y = 0.0f;
        Normalize(&self->facing);
        self->facing.w = 0.0f;
        Sub(&self->up, &self->target->pos, &self->pos);
        Normalize(&self->up);
        Sub(&d, &self->target->pos, &self->start);
        if (self->length > 3.0f) {
            SetLength(&d, self->length - 3.0f);
        } else {
            SetLength(&d, self->length);
        }
        AddTo(&d, &self->start);
        {
            float one = 1.0f;
            float next = self->progressRate + self->progress;
            self->progress = *MinRef(&one, &next);
        }
        Lerp(&self->pos, &self->start, &d, self->progress);
        if (self->progress >= 1.0f || self->released) {
            float limit = 0.4f;
            self->field_B08 = 1;
            self->field_B0 = self->field_194;
            Launch(self, *MinRef(&limit, &self->field_168) * 0.2f);
            ReleaseGun(self);
        }
        break;
    case 4: {
        HookParams *params = self->target->params;

        if (!(controls->buttons & 0x40) || self->field_344 != 0x16) {
            float limit = 0.2f;
            float rise = self->velocity.y + 0.1f;
            self->field_B08 = 1;
            self->field_B0 = *MinRef(&limit, &rise);
            Launch(self, 0.21f);
            ReleaseGun(self);
        } else {
            float height;

            Sub(&self->up, &self->target->pos, &self->pos);
            Normalize(&self->up);
            GU_AccelDescel__FPffT0fff(&self->length, params->length, &self->lengthSpeed, 0.1f, 0.2f, 0.5f);
            Sub(&d, &self->pos, &self->target->pos);
            SetLength(&d, self->length);
            Add(&self->pos, &self->target->pos, &d);
            Copy4(&old, &self->pos);
            Add(&self->pos, &self->pos, &self->velocity);
            self->pos.y -= 0.01f;
            Sub(&d, &self->pos, &self->target->pos);
            SetLength(&d, self->length);
            Add(&self->pos, &self->target->pos, &d);
            Sub(&self->velocity, &self->pos, &old);
            Scale(&self->velocity, 0.99f);
            accel = controls->stick;
            if (self->pushing) {
                Copy3(&accel, &self->push);
                if (Dot(&self->push, &self->velocity) < 0.0f || -d.y < 2.0f) {
                    self->pushing = 0;
                }
            } else {
                Scale(&accel, 0.006f);
            }
            AddTo(&self->velocity, &accel);
            Copy3(&d, &CamBasis()[2]);
            d.y = 0.0f;
            Normalize(&d);
            if (!HOOKSHOT_DoGroundColl__FP7RATCHETPfP4VEC3(self, &height, &normal)) {
                if (self->pos.y < height + 0.4f) {
                    self->pos.y = height + 0.4f;
                }
            }
        }
        break;
    }
    }
}
