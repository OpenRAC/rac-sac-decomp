/* Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the guard running to a point at the given speed.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float posW;                             /* 0x3C */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct GuardPropState {
    int unk_00;                             /* 0x00 */
    float speed;                            /* 0x04 */
    VEC3 target;                            /* 0x08 */
    float velocityX;                        /* 0x14 */
    float velocityZ;                        /* 0x18 */
} GuardPropState;

extern VEC3 g_zeroVec3;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Lvl01GuardProp_RunToPoint__FP4MobyfPC4VEC3(Moby *self, float speed, const VEC3 *point)
{
    GuardPropState *state = self->state;

    self->mode = 7;
    state->velocityX = g_zeroVec3.x;
    state->velocityZ = g_zeroVec3.z;
    state->speed = speed;
    CopyVec3(&state->target, point);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 8, 0.125f, 0, 1, 0.0f);
}
