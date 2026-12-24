/* Lvl01GuardProp_Init__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a guard up: a random idle time, the idle animation, its animation callback and one
 * of two shades, the lighter one for a guard that carries a light.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct Moby;
struct Spotlight;

typedef struct GuardParams {
    unsigned char hasLight;         /* 0x00 */
} GuardParams;

typedef struct GuardState {
    struct Spotlight *spotlight;    /* 0x00 */
    float speed;                    /* 0x04 */
    VEC3 target;                    /* 0x08 */
    float velocityX;                /* 0x14 */
    float velocityZ;                /* 0x18 */
} GuardState;

typedef struct AnimState {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby); /* 0xB0 */
} AnimState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    GuardParams *params;            /* 0x54 */
    GuardState *state;              /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

extern int rand(void);
extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);
extern void Lvl01GuardProp_PostAnimCallback__FP4Moby(Moby *moby);

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

int Lvl01GuardProp_Init__FP4Moby(Moby *self)
{
    GuardParams *params = self->params;
    GuardState *state = self->state;

    self->timer = RandomRange(5.0f, 10.0f);
    MOBY_SnapMobyAnimRandStart__FP4MobyUi(self, 0);
    self->anim->postAnim = Lvl01GuardProp_PostAnimCallback__FP4Moby;
    state->spotlight = 0;
    self->color = params->hasLight ? 0xFFAAAAAA : 0xFF191919;
    return 1;
}
