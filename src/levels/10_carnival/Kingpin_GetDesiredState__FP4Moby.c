/* Kingpin_GetDesiredState__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next state of the kingpin: at alert level 2 he reacts to a noise when
 * he is suspicious, his noise timer is zero and a guard still lives; at level 3 he
 * catches Clank when the mission may fail. Otherwise he keeps his state.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct CapturedClankState {
    char pad_00[0xC];
    unsigned char captureType;      /* 0x0C */
} CapturedClankState;

typedef struct KingpinVars {
    char pad_00[0x78];
    unsigned char suspicious;       /* 0x78 */
    char pad_79[3];
    float noiseTimer;               /* 0x7C */
    char pad_80[0x10];
    int alertLevel;                 /* 0x90 */
    char pad_94[0x58];
    State *current;                 /* 0xEC */
    char pad_F0[0x34];
    State hearNoise;                /* 0x124 */
    char pad_130[0x10];
    CapturedClankState capturedClank;   /* 0x140 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *vars;              /* 0x58 */
} Moby;

extern int Kingpin_GetLivingGuardCount__FP4Moby(Moby *self);
extern int Kingpin_ShouldFail__FP4Moby(Moby *self);

State *Kingpin_GetDesiredState__FP4Moby(Moby *self)
{
    KingpinVars *vars = self->vars;
    State *current = vars->current;

    switch (vars->alertLevel) {
    case 2:
        if (vars->noiseTimer == 0.0f && vars->suspicious && Kingpin_GetLivingGuardCount__FP4Moby(self) != 0)
            return &vars->hearNoise;
        break;
    case 3:
        if (Kingpin_ShouldFail__FP4Moby(self)) {
            CapturedClankState *captured = &vars->capturedClank;

            captured->captureType = 0;
            return (State *)captured;
        }
        break;
    }
    return current;
}
