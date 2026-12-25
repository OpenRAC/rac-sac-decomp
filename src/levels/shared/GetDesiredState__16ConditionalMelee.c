/* GetDesiredState__16ConditionalMelee -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the attack animation is over, restarts the delay and returns the next state; when
 * the machine chooses this very state again, the state is ended and begun anew.
 */

struct Moby;
struct ConditionalMelee;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct VirtualSlot {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self);       /* 0x04 */
} VirtualSlot;

typedef struct StateVTable {
    char pad_00[0x20];
    VirtualSlot begin;              /* 0x20 */
    char pad_28[0x20];
    VirtualSlot end;                /* 0x48 */
} StateVTable;

typedef struct ConditionalMeleeConfig {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} ConditionalMeleeConfig;

typedef struct ConditionalMelee {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    const StateVTable *vtable;      /* 0x08 */
    float timer;                    /* 0x0C */
    ConditionalMeleeConfig *config; /* 0x10 */
    struct ConditionalMelee *next;  /* 0x14 */
} ConditionalMelee;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern ConditionalMelee *GetDesiredStateDefault__12StateMachine(StateMachine *self);

ConditionalMelee *GetDesiredState__16ConditionalMelee(ConditionalMelee *self)
{
    ConditionalMelee *state;

    if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1))
        return self;
    self->timer = self->config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    if (self->next != 0)
        return self->next;
    state = GetDesiredStateDefault__12StateMachine(self->machine);
    if (state == self) {
        self->vtable->end.call((char *)self + self->vtable->end.delta);
        self->vtable->begin.call((char *)self + self->vtable->begin.delta);
        return self;
    }
    return state;
}
