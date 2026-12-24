/* Lvl04GondalaCombatCtrl_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the state of the gondola fight, or refuses when it has no carrier path.
 */

typedef struct CombatCtrlState {
    struct Moby *carrier;           /* 0x00 */
    struct Moby *gondola;           /* 0x04 */
    unsigned int wave;              /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
} CombatCtrlState;

typedef struct CombatCtrlParams {
    void *path;                     /* 0x00 */
} CombatCtrlParams;

typedef struct Moby {
    char pad_00[0x54];
    CombatCtrlParams *params;       /* 0x54 */
    CombatCtrlState *state;         /* 0x58 */
} Moby;

int Lvl04GondalaCombatCtrl_Init__FP4Moby(Moby *self)
{
    CombatCtrlParams *params = self->params;
    CombatCtrlState *state = self->state;

    if (params->path == 0)
        return 0;
    state->carrier = 0;
    state->gondola = 0;
    state->wave = 0;
    state->unk_0C = 0;
    return 1;
}
