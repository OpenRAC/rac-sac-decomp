/* CupidArrow_Update__FP4Mobyf -- 984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates an arrow of Cupid: it waits, flies along its up axis for three
 * seconds and is destroyed. In mode 2 it is drawn back from its start point,
 * then released with a sound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CupidArrowState {
    float speed;                    /* 0x00 */
    float delay;                    /* 0x04 */
    VEC3 start;                     /* 0x08 */
} CupidArrowState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    float field_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CupidArrowState *state;         /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
    float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void ScaleAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Smooth step between two values. */
static __inline__ float Ease(const float *from, const float *to, float t)
{
    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    return (*to - *from) * (t * t * -2.0f * t + t * t * 3.0f) + *from;
}

static __inline__ void EaseVector(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = Ease(&from->x, &to->x, t);
    out->y = Ease(&from->y, &to->y, t);
    out->z = Ease(&from->z, &to->z, t);
}

void CupidArrow_Update__FP4Mobyf(Moby *self, float dt)
{
    CupidArrowState *state = self->state;

    if (self->mode == 0) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= state->delay) {
            self->mode = 1;
            self->timer = 0.0f;
            self->flags &= ~0x20;
        }
    } else if (self->mode == 1) {
        AddScaled(&self->pos, &self->up, state->speed / Length(&self->up));
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 3.0f)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    } else if (self->mode == 2) {
        VEC3 drawn;

        self->timer += 1.0f / 50.0f;
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        ScaleAdd(&drawn, &state->start, &self->up, -0.2f);
        EaseVector(&self->pos, &state->start, &drawn, self->timer);
        if (self->timer >= 1.0f) {
            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x61536695, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->mode = 1;
            self->timer = 0.0f;
        }
    }
}
