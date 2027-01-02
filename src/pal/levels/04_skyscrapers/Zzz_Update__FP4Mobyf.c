/* Zzz_Update__FP4Mobyf -- 1776 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame step of a sleeping "Zzz" letter: waits, fades and grows in, drifts,
 * then fades and shrinks out before it starts again or is destroyed.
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

typedef struct Zzz_Config {
    float scale; /* 0x00 */
    char pad_04[0x8];
    float holdTime; /* 0x0C */
    float fadeInStep; /* 0x10 */
    float fadeOutStep; /* 0x14 */
} Zzz_Config;

typedef struct ZzzState {
    const Zzz_Config *config; /* 0x00 */
    char pad_04[0x14];
    VEC3 startPos; /* 0x18 */
    unsigned char repeat; /* 0x24 */
} ZzzState;

typedef struct Moby {
    VEC4 right; /* 0x00 */
    VEC4 forward; /* 0x10 */
    VEC4 up; /* 0x20 */
    VEC3 pos; /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    ZzzState *state; /* 0x58 */
    char pad_5C[0xC];
    unsigned int color; /* 0x68 */
    char pad_6C[0x4];
    float timer; /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern void Zzz_UpdateMotion__FP4Moby(Moby *self);

/* Interpolates between two whole numbers. */
static __inline__ unsigned int Lerp(const unsigned int *from, unsigned int to, float t)
{
    return (unsigned int)((float)(to - *from) * t) + *from;
}

/* Fades the moby in its colour word. */
static __inline__ void SetOpacity(Moby *self, float t)
{
    unsigned int transparent = 0;

    self->color = (self->color & 0xFFFFFF) | (Lerp(&transparent, 255, t) << 24);
}

/* Smooth growth from almost nothing to a full size. */
static __inline__ float EaseInOut(const float *to, float t)
{
    if (t <= 0.0001f) {
        return 0.01f;
    }
    if (t >= 0.999f) {
        return *to;
    }
    return (*to - 0.01f) * (t * t * -2.0f * t + t * t * 3.0f) + 0.01f;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float len2;
    float ratio;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    ratio = length / sqrtf(len2);
    v->x = v->x * ratio;
    v->y = v->y * ratio;
    v->z = v->z * ratio;
}

static __inline__ void SetScale(Moby *moby, float scale)
{
    SetLength(&moby->right, scale);
    SetLength(&moby->forward, scale);
    SetLength(&moby->up, scale);
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Zzz_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    ZzzState *state = self->state;
    const Zzz_Config *config = state->config;

    switch (self->mode) {
    case 0:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 0.0f) {
            self->mode = 1;
            self->timer = 0.0f;
        }
        break;

    case 1:
        self->timer += config->fadeInStep;
        if (self->timer > 1.0f) {
            self->timer = 1.0f;
        }
        SetOpacity(self, self->timer);
        SetScale(self, EaseInOut(&config->scale, self->timer));
        if (self->timer >= 1.0f) {
            self->timer = 0.0f;
            self->mode = 2;
        }
        Zzz_UpdateMotion__FP4Moby(self);
        break;

    case 2:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= config->holdTime) {
            self->mode = 3;
            self->timer = 1.0f;
        }
        Zzz_UpdateMotion__FP4Moby(self);
        break;

    case 3:
        self->timer -= config->fadeOutStep;
        if (self->timer < 0.0f) {
            self->timer = 0.0f;
        }
        SetOpacity(self, self->timer);
        SetScale(self, EaseInOut(&config->scale, self->timer));
        if (self->timer <= 0.0f) {
            if (!state->repeat) {
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
            CopyVec3(&self->pos, &state->startPos);
            self->mode = 1;
            self->timer = 0.0f;
        }
        Zzz_UpdateMotion__FP4Moby(self);
        break;
    }
}
