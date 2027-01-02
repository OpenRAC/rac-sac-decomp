/* Lvl04GondalaCombatCtrl_StartWave__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the fight in its waiting mode for the seconds the next wave asks for.
 */

typedef struct CombatCtrlState {
    struct Moby *carrier;           /* 0x00 */
    struct Moby *gondola;           /* 0x04 */
    unsigned int wave;              /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
} CombatCtrlState;

typedef struct CombatCtrlParams {
    char pad_00[0x19];
    unsigned char delays[4];        /* 0x19 */
    unsigned char henchbots[4];     /* 0x1D */
    unsigned char eliteHenchbots[4];    /* 0x21 */
    unsigned char expats[4];        /* 0x25 */
} CombatCtrlParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CombatCtrlParams *params;       /* 0x54 */
    CombatCtrlState *state;         /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

static __inline__ void SetMode(Moby *self, int mode, float timer)
{
    self->mode = mode;
    self->timer = timer;
}

void Lvl04GondalaCombatCtrl_StartWave__FP4Moby(Moby *self)
{
    CombatCtrlState *state = self->state;
    CombatCtrlParams *params = self->params;

    state->unk_0C = 0;
    SetMode(self, 2, params->delays[state->wave] * 25);
}
