/* func_L03_152328 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up one dust sprite of the suck cannon with a random angle, one of the
 * two dust materials, a size and the frame it starts on. Its
 * alpha is first cleared and then overwritten when the sprite starts visible.
 */

typedef struct SuckDust {
    int frame;              /* 0x00 */
    float angle;            /* 0x04 */
    float alpha;            /* 0x08 */
    void *material;         /* 0x0C */
    float size;             /* 0x10 */
    unsigned int color;     /* 0x14 */
} SuckDust;

typedef struct SuckDustParams {
    char pad_00[0x20];
    float size;             /* 0x20 */
} SuckDustParams;

extern void *g_suckCannonDustMat1;
extern void *g_suckCannonDustMat2;
extern int rand(void);

static __inline__ float RandomUnit(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomUnit();
}

static __inline__ int RandomInt(int n)
{
    return rand() % n;
}

void func_L03_152328(SuckDust *self, const SuckDustParams *params, int randomFrame, int visible)
{
    self->angle = RandomRange(-3.14159274f, 3.14159274f);
    self->material = (rand() & 1) ? g_suckCannonDustMat1 : g_suckCannonDustMat2;
    self->size = params ? params->size : 0.45f;
    self->color = 0x00FFFFFF;
    self->alpha = 0.0f;
    if (randomFrame) {
        self->frame = RandomInt(6);
    } else if (visible) {
        self->frame = 1;
        self->alpha = 1.0f;
    } else {
        self->frame = 6;
    }
}
