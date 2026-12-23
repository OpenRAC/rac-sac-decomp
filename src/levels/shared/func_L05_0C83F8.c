/* func_L05_0C83F8 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a weapon state machine and its five states.
 */

typedef struct State {
    void *owner;                    /* 0x00 */
    void *next;                     /* 0x04 */
    const char *vtable;             /* 0x08 */
} State;

typedef struct WeaponState {
    State state;                    /* 0x00 */
    int unk_0C;                     /* 0x0C */
} WeaponState;

typedef struct WeaponStateMachine {
    char base[0x14];                /* 0x00 */
    State noWeapon;                 /* 0x14 */
    WeaponState idle;               /* 0x20 */
    WeaponState pullOut;            /* 0x30 */
    WeaponState fire;               /* 0x40 */
    WeaponState disableSecondary;   /* 0x50 */
} WeaponStateMachine;

extern WeaponStateMachine *__12StateMachine(WeaponStateMachine *self);
extern const char _vt$5State[];
extern const char _vt$8NoWeapon[];
extern const char _vt$10WeaponIdle[];
extern const char _vt$19WeaponPullOutSynced[];
extern const char _vt$16WeaponFireSynced[];
extern const char _vt$16DisableSecondary[];

static __inline__ void ConstructState(State *self, const char *vtable)
{
    self->vtable = _vt$5State;
    self->owner = 0;
    self->vtable = vtable;
    self->next = 0;
}

WeaponStateMachine *func_L05_0C83F8(WeaponStateMachine *self)
{
    __12StateMachine(self);
    ConstructState(&self->noWeapon, _vt$8NoWeapon);
    ConstructState(&self->idle.state, _vt$10WeaponIdle);
    ConstructState(&self->pullOut.state, _vt$19WeaponPullOutSynced);
    ConstructState(&self->fire.state, _vt$16WeaponFireSynced);
    ConstructState(&self->disableSecondary.state, _vt$16DisableSecondary);
    return self;
}
