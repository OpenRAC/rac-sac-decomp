/* Begin__12ChuuninReset -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the state: modes 1 to 4 blend to animation 10 over an eighth
 * of a second.
 *
 * The retail code has the same blend call in two branches, one for modes 1, 4 and
 * 2 and one for mode 3; both are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ChuuninState {
    char pad_00[0xBC];
    unsigned char phase;                    /* 0xBC */
} ChuuninState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    void *params;                        /* 0x54 */
    ChuuninState *state;                 /* 0x58 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    struct State *current;                  /* 0x04 */
    struct State *previous;                 /* 0x08 */
    int *owner;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__12ChuuninReset(State *self)
{
    Moby *moby = self->machine->moby;
    ChuuninState *state = moby->state;

    if (moby->mode != 0) {
        if (moby->mode == 1 || moby->mode == 4 || moby->mode == 2)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
        else if (moby->mode == 3)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 10, 0.125f, 0, 1, 0.0f);
    }
    state->phase = 3;
}
