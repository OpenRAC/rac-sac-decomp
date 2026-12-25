/* GetDesiredState__10ArenaMelee -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the attack until its animation is over. Then a parent behaviour takes
 * over again; without one the state machine chooses the next state: this attack chosen
 * again restarts, otherwise the number of opportunities to skip is reset.
 */

typedef struct VirtualSlot {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self);        /* 0x04 */
} VirtualSlot;

typedef struct VirtualTable {
    VirtualSlot slot[10];           /* 0x00 */
} VirtualTable;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaMeleeConfig {
    char pad_00[0x34];
    float skips;                    /* 0x34 */
} ArenaMeleeConfig;

typedef struct ArenaMelee {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const VirtualTable *vtbl;       /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    const ArenaMeleeConfig *config; /* 0x10 */
    struct ArenaMelee *parent;      /* 0x14 */
    unsigned int skips;             /* 0x18 */
} ArenaMelee;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern ArenaMelee *GetDesiredStateDefault__12StateMachine(StateMachine *self);

#define CALL_VIRTUAL(object, n) \
    ((object)->vtbl->slot[n].call((char *)(object) + (object)->vtbl->slot[n].delta))

ArenaMelee *GetDesiredState__10ArenaMelee(ArenaMelee *self)
{
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        ArenaMelee *next;

        if (self->parent != 0)
            return self->parent;
        next = GetDesiredStateDefault__12StateMachine(self->machine);
        if (next == self) {
            CALL_VIRTUAL(self, 9);
            CALL_VIRTUAL(self, 4);
        } else {
            self->skips = (unsigned int)self->config->skips;
        }
        return next;
    }
    return self;
}
