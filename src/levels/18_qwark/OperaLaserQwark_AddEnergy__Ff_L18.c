/* OperaLaserQwark_AddEnergy__Ff -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Charges the laser Qwark by a tenth of the given amount, up to a full charge.
 */

/* Base of the effects a moby draws with itself. */
typedef struct EffectCallback {
    struct EffectCallback *previous;    /* 0x00 */
    struct EffectCallback *next;        /* 0x04 */
    const void *vtable;                 /* 0x08 */
} EffectCallback;

typedef struct QwarkLaserEyes {
    EffectCallback base;            /* 0x000 */
    char pad_0C[0x140];
} QwarkLaserEyes;

typedef struct OperaLaserQwarkState {
    float energy;                   /* 0x000 */
    QwarkLaserEyes eyes;            /* 0x004 */
    int sound;                      /* 0x150 */
    unsigned char stopped;          /* 0x154 */
} OperaLaserQwarkState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    OperaLaserQwarkState *state;    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern Moby *D_L18_00214250;

void OperaLaserQwark_AddEnergy__Ff(float amount)
{
    if (D_L18_00214250 != 0) {
        OperaLaserQwarkState *state = D_L18_00214250->state;

        amount *= 0.1f;
        state->energy += amount;
        if (state->energy > 1.0f)
            state->energy = 1.0f;
    }
}
