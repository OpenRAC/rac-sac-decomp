/* Begin__19BasicFireProjectile -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blends in the firing animation, picks its speed at random within the
 * configured range when one is given, and resets the shot counter.
 */

typedef struct AnimState {
    char pad_00[0x10];
    float speed;             /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;         /* 0x48 */
} Moby;

typedef struct BasicFireProjectileConfig {
    unsigned int anim;       /* 0x00 */
    int shotCount;           /* 0x04 */
    const float *shotTimes;  /* 0x08 */
    float minSpeed;          /* 0x0C */
    float maxSpeed;          /* 0x10 */
} BasicFireProjectileConfig;

typedef struct BasicFireProjectileData {
    unsigned char shotsFired;  /* 0x00 */
} BasicFireProjectileData;

typedef struct StateMachine {
    char pad_00[0xC];
    BasicFireProjectileData *data;                /* 0x0C */
    struct Moby *moby;       /* 0x10 */
} StateMachine;

typedef struct BasicFireProjectile {
    int unk_00;
    StateMachine *machine;                    /* 0x04 */
    const void *vtable;                       /* 0x08 */
    const BasicFireProjectileConfig *config;  /* 0x0C */
    struct BasicFireProjectile *next;         /* 0x10 */
} BasicFireProjectile;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int rand(void);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

void Begin__19BasicFireProjectile(BasicFireProjectile *self)
{
    Moby *moby = self->machine->moby;
    BasicFireProjectileData *data = self->machine->data;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    if (self->config->minSpeed != 0.0f && self->config->maxSpeed != 0.0f) {
        float min = self->config->minSpeed;
        float max = self->config->maxSpeed;

        if (min == max)
            moby->anim->speed = min;
        else
            moby->anim->speed = RandomRange(min, max);
    }
    data->shotsFired = 0;
}
