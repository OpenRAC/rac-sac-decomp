/* Update__12ChuuninResetf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Only a clone acts here: once its animation is done, it is removed.
 *
 * Modes 0 to 3 are tested one by one although all four simply return; the retail
 * code does the same.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    void *params;                        /* 0x54 */
    void *state;                         /* 0x58 */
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

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void Chuunin_KillClone__FP4Mobyb(Moby *moby, int explode);

void Update__12ChuuninResetf(State *self, float dt)
{
    Moby *moby = self->machine->moby;

    if (moby->mode == 0) return;
    if (moby->mode == 1) return;
    if (moby->mode == 2) return;
    if (moby->mode == 3) return;
    if (moby->mode == 4) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            Chuunin_KillClone__FP4Mobyb(moby, 0);
    }
}
