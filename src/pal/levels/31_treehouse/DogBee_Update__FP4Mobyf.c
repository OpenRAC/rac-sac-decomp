/* DogBee_Update__FP4Mobyf -- 280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies a bee forward for a second while it fades out, then removes it.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct ApeInstance {
    char pad_00[0xA0];
    unsigned long long word;        /* 0xA0 */
} ApeInstance;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    int pad_2C;
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x10];
    ApeInstance *object;            /* 0x4C */
    char pad_50[0x20];
    float age;                      /* 0x70 */
} Moby;

extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

/* The blend alpha is bits 41 to 48 of the word. */
static __inline__ void SetBlendAlpha(ApeInstance *self, unsigned char alpha)
{
    self->word = (self->word & ~(0xFFULL << 41)) | ((unsigned long long)alpha << 41);
}

static __inline__ void SetAlpha(Moby *moby, unsigned char alpha)
{
    if (moby->object != 0)
        SetBlendAlpha(moby->object, alpha);
}

void DogBee_Update__FP4Mobyf(Moby *self, float timeStep)
{
    AddScaled(&self->pos, &self->forward, 11.0f / 25.0f);
    self->age += 1.0f / 25.0f;
    if (self->age > 1.0f)
        self->age = 1.0f;
    SetAlpha(self, MU_LerpColor__FUiUif(0xFF, 0, self->age));
    if (self->age >= 1.0f)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
