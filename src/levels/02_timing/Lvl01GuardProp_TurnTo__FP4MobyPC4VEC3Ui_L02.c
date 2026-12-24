/* Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a turning animation and makes the guard turn to a point, with no velocity.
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

extern VEC3 g_zeroVec3;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Lvl01GuardProp_TurnTo__FP4MobyPC4VEC3Ui(Moby *self, const VEC3 *target, unsigned int anim)
{
    GuardState *state = self->state;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, 0.125f, 0, 1, 0.0f);
    self->mode = 6;
    Copy(&state->target, target);
    state->velocityX = g_zeroVec3.x;
    state->velocityZ = g_zeroVec3.z;
}
