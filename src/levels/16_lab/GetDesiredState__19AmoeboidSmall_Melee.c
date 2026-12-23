/* GetDesiredState__19AmoeboidSmall_Melee -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the melee attack until its animation is done or the target can no longer be
 * attacked, then arms the cooldown and picks the next state, restarting the melee attack
 * when the default choice is the melee attack itself.
 */

typedef struct Moby Moby;
typedef struct AmoeboidSmall_Melee AmoeboidSmall_Melee;

typedef struct Navigate {
    char pad_00[0x48];
    Moby *field_48;                 /* 0x48 */
} Navigate;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *nav;                  /* 0x54 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct VtblEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self);       /* 0x04 */
} VtblEntry;

typedef struct StateVtbl {
    char pad_00[0x20];
    VtblEntry begin;                /* 0x20 */
    char pad_28[0x20];
    VtblEntry end;                  /* 0x48 */
} StateVtbl;

typedef struct MeleeParams {
    char pad_00[0xC];
    float cooldown;                 /* 0x0C */
} MeleeParams;

struct AmoeboidSmall_Melee {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    StateVtbl *vtbl;                /* 0x08 */
    float cooldown;                 /* 0x0C */
    MeleeParams *params;             /* 0x10 */
    AmoeboidSmall_Melee *next;            /* 0x14 */
};

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern AmoeboidSmall_Melee *GetDesiredStateDefault__12StateMachine(StateMachine *self);

AmoeboidSmall_Melee *GetDesiredState__19AmoeboidSmall_Melee(AmoeboidSmall_Melee *self)
{
    Moby *moby = self->machine->moby;
    Navigate *nav = moby->nav;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1) || (nav->field_48 != 0 && nav->field_48->mode != 0)) {
        AmoeboidSmall_Melee *state;

        self->cooldown = self->params->cooldown;
        if (self->next != 0) {
            return self->next;
        }
        state = GetDesiredStateDefault__12StateMachine(self->machine);
        if (state != self) {
            return state;
        }
        self->vtbl->end.func((char *)self + self->vtbl->end.delta);
        self->vtbl->begin.func((char *)self + self->vtbl->begin.delta);
    }
    return self;
}
