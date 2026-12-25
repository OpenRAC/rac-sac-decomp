/* CanActivate__8CPCharge -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the charge may start: the moby is in its normal mode, charging is
 * enabled, neither the charge nor the grow state is running, the lawnmower is
 * not active and the target is at least 25 units away.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    struct PirateVars *vars;     /* 0x58 */
} Moby;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    void *data;                 /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

typedef struct PirateVars {
    char pad_00[0x8C];
    State grow;                 /* 0x8C */
    char pad_94[0x7C];
    unsigned int target;        /* 0x110 */
    char pad_114[0x8];
    unsigned char canCharge;    /* 0x11C */
} PirateVars;

extern int DamLawnmower_IsActive__Fv(void);
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

int CanActivate__8CPCharge(State *self)
{
    Moby *moby = self->machine->moby;
    PirateVars *vars = moby->vars;

    if (moby->mode != 0) {
        return 0;
    }
    if (vars->canCharge == 0 || self->machine->current == self || DamLawnmower_IsActive__Fv()) {
        return 0;
    }
    if (self->machine->current == &vars->grow) {
        return 0;
    }
    return ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(vars->target, &self->machine->moby->pos) >= 625.0f;
}
