/* Lvl01GuardProp_WalkForward__FP4Mobyff -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the guard's walk over the given distance at the given speed, unless
 * it is already walking.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct GuardPropState {
    int unk_00;
    float speed;                    /* 0x04 */
    VEC3 target;                    /* 0x08 */
    float velocityX;               /* 0x14 */
    float velocityZ;               /* 0x18 */
} GuardPropState;

typedef struct GuardPropParams {
    unsigned char unk_00;
    unsigned char holdIdle;         /* 0x01 */
} GuardPropParams;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x54 - 0x47];
    GuardPropParams *params;        /* 0x54 */
    GuardPropState *state;          /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float value;                    /* 0x70: idle time, distance left or damage */
} Moby;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Lvl01GuardProp_WalkForward__FP4Mobyff(Moby *moby, float distance, float speed)
{
    if (moby->mode != 4) {
        GuardPropState *state = moby->state;

        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
        moby->mode = 4;
        moby->value = distance;
        state->speed = speed;
    }
}
