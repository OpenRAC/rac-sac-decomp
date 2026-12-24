/* MuzzleFlash_Create__FP11MuzzleFlashPC17MuzzleFlashParams -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a muzzle flash: picks a random size, colour and rotation for each of its
 * two cards and a random number of frames to live.
 */

typedef struct MuzzleFlash {
    int framesLeft;                         /* 0x00 */
    float cosine0;                          /* 0x04 */
    float sine0;                            /* 0x08 */
    float cosine1;                          /* 0x0C */
    float sine1;                            /* 0x10 */
    float size0;                            /* 0x14 */
    float size1;                            /* 0x18 */
    unsigned int color0;                    /* 0x1C */
    unsigned int color1;                    /* 0x20 */
} MuzzleFlash;

typedef struct MuzzleFlashParams {
    int minFrames;                          /* 0x00 */
    int maxFrames;                          /* 0x04 */
    float minSize0;                         /* 0x08 */
    float maxSize0;                         /* 0x0C */
    unsigned int fromColor0;                /* 0x10 */
    unsigned int toColor0;                  /* 0x14 */
    float minSize1;                         /* 0x18 */
    float maxSize1;                         /* 0x1C */
    unsigned int fromColor1;                /* 0x20 */
    unsigned int toColor1;                  /* 0x24 */
} MuzzleFlashParams;

extern int rand(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomIndex(high - low);
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void RandomRotation(float *sine, float *cosine)
{
    float angle = RandomFloat(-3.14159274f, 3.14159274f);
    float c = cosf(angle);

    *sine = SinFromCos(angle, c);
    *cosine = c;
}

void MuzzleFlash_Create__FP11MuzzleFlashPC17MuzzleFlashParams(MuzzleFlash *self, const MuzzleFlashParams *params)
{
    self->size0 = RandomFloat(params->minSize0, params->maxSize0);
    self->color0 = MU_LerpColor__FUiUif(params->fromColor0, params->toColor0, RandomUnit());
    RandomRotation(&self->sine0, &self->cosine0);
    self->size1 = RandomFloat(params->minSize1, params->maxSize1);
    self->color1 = MU_LerpColor__FUiUif(params->fromColor1, params->toColor1, RandomUnit());
    RandomRotation(&self->sine1, &self->cosine1);
    self->framesLeft = RandomInt(params->minFrames, params->maxFrames);
}
