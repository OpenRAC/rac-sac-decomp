/* GetDesiredState__16ArenaWindUpMelee -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the attack until its last phase is over, then takes the state set to follow it
 * or else the default state of the machine. When that is the attack again, the attack is ended and begun anew.
 */

typedef struct ArenaWindUpMelee ArenaWindUpMelee;

typedef struct WindUpData {
    float time;                 /* 0x00 */
    unsigned char phase;        /* 0x04 */
} WindUpData;

typedef struct StateMachine {
    char pad_00[0x0C];          /* 0x00 */
    WindUpData *data;           /* 0x0C */
} StateMachine;

typedef struct VirtualEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void (*func)(void *self);   /* 0x04 */
} VirtualEntry;

struct ArenaWindUpMelee {
    char pad_00[0x04];          /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    const VirtualEntry *vtable; /* 0x08 */
    char pad_0C[0x08];          /* 0x0C */
    ArenaWindUpMelee *next;     /* 0x14 */
};

extern ArenaWindUpMelee *GetDesiredStateDefault__12StateMachine(StateMachine *self);

ArenaWindUpMelee *GetDesiredState__16ArenaWindUpMelee(ArenaWindUpMelee *self)
{
    StateMachine *machine = self->machine;
    ArenaWindUpMelee *next;

    if (machine->data->phase == 4) {
        if (self->next != 0)
            return self->next;
        next = GetDesiredStateDefault__12StateMachine(machine);
        if (next == self) {
            self->vtable[9].func((char *)self + self->vtable[9].delta);
            self->vtable[4].func((char *)self + self->vtable[4].delta);
        }
        return next;
    }
    return self;
}
