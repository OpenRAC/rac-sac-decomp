/* GetDesiredState__19ArenaFireProjectile -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the attack active until it is done, then asks the state machine for the
 * next state and restarts the attack if it is chosen again.
 */

typedef struct ArenaFireProjectile ArenaFireProjectile;

typedef struct VirtualEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void (*func)(void *self);   /* 0x04 */
} VirtualEntry;

typedef struct StateVtable {
    VirtualEntry entries_00[4];
    VirtualEntry begin;         /* 0x20 */
    VirtualEntry entries_28[4];
    VirtualEntry end;           /* 0x48 */
} StateVtable;

typedef struct FireData {
    char pad_00[0xC];
    unsigned char done;         /* 0x0C */
} FireData;

typedef struct StateMachine {
    char pad_00[0xC];
    FireData *data;             /* 0x0C */
} StateMachine;

struct ArenaFireProjectile {
    void *owner;                /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    const StateVtable *vtable;  /* 0x08 */
};

extern ArenaFireProjectile *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

static __inline__ void Restart(ArenaFireProjectile *self)
{
    self->vtable->end.func((char *)self + self->vtable->end.delta);
    self->vtable->begin.func((char *)self + self->vtable->begin.delta);
}

ArenaFireProjectile *GetDesiredState__19ArenaFireProjectile(ArenaFireProjectile *self)
{
    if (self->machine->data->done) {
        ArenaFireProjectile *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self)
            Restart(self);
        return next;
    }
    return self;
}
