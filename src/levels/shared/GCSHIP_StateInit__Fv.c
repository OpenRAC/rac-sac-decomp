/* GCSHIP_StateInit__Fv -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the four states of the ship in one block, and initializes them.
 */

typedef struct GCSHIP_State GCSHIP_State;

typedef struct GCSHIP_StateVTable {
    char pad_00[8];
    short initThis;                 /* 0x08 */
    char pad_0A[2];
    void (*init)(void *self);       /* 0x0C */
} GCSHIP_StateVTable;

struct GCSHIP_State {
    const GCSHIP_StateVTable *vtable;       /* 0x00 */
};

typedef struct GCSHIP {
    char pad_00[0x6C];
    GCSHIP_State *states[4];        /* 0x6C, idle, shoot, stun and death */
    GCSHIP_State *storage;          /* 0x7C */
} GCSHIP;

extern GCSHIP g_gcship;
extern const GCSHIP_StateVTable _vt$16GCSHIP_IdleState;
extern const GCSHIP_StateVTable _vt$17GCSHIP_ShootState;
extern const GCSHIP_StateVTable _vt$16GCSHIP_StunState;
extern const GCSHIP_StateVTable _vt$17GCSHIP_DeathState;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

/* The constructors of the states: nothing to do when there is no memory. */
static __inline__ GCSHIP_State *MakeIdleState(GCSHIP_State *memory)
{
    if (memory)
        memory->vtable = &_vt$16GCSHIP_IdleState;
    return memory;
}

static __inline__ GCSHIP_State *MakeShootState(GCSHIP_State *memory)
{
    if (memory)
        memory->vtable = &_vt$17GCSHIP_ShootState;
    return memory;
}

static __inline__ GCSHIP_State *MakeStunState(GCSHIP_State *memory)
{
    if (memory)
        memory->vtable = &_vt$16GCSHIP_StunState;
    return memory;
}

static __inline__ GCSHIP_State *MakeDeathState(GCSHIP_State *memory)
{
    if (memory)
        memory->vtable = &_vt$17GCSHIP_DeathState;
    return memory;
}

static __inline__ void InitState(GCSHIP_State *state)
{
    state->vtable->init((char *)state + state->vtable->initThis);
}

void GCSHIP_StateInit__Fv(void)
{
    GCSHIP *ship = &g_gcship;
    GCSHIP_State **states = ship->states;
    int i;

    ship->storage = _Alloc__6ApeMemUi10ApeMemPooli(0x1C, 0, 16);
    states[0] = MakeIdleState(ship->storage);
    states[1] = MakeShootState(ship->storage + 1);
    states[2] = MakeStunState(ship->storage + 2);
    states[3] = MakeDeathState(ship->storage + 3);
    for (i = 0; i < 4; i++)
        InitState(states[i]);
}
