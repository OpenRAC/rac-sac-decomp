/* func_L11_112E78 -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the states a weapon holder can be in, then the state machine that runs
 * them.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of its owner; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct WeaponStates {
    State noWeapon;                         /* 0x00 */
    State weaponCreate;                     /* 0x0C */
    State weaponIdle;                       /* 0x18 */
    char pad_24[0x4];
    State weaponFire;                       /* 0x28 */
    char pad_34[0x4];
    State weaponIdleMatching;               /* 0x38 */
    char pad_44[0x4];
    State weaponVacuumSuck;                 /* 0x48 */
    char pad_54[0x8];
    State weaponFireMatching;               /* 0x5C */
    char pad_68[0x4];
    State weaponPullOut;                    /* 0x6C */
    char pad_78[0x4];
    StateMachine machine;                   /* 0x7C */
} WeaponStates;

extern const char _vt$5State[];
extern const char _vt$8NoWeapon[];
extern const char _vt$12WeaponCreate[];
extern const char _vt$10WeaponIdle[];
extern const char _vt$10WeaponFire[];
extern const char _vt$18WeaponIdleMatching[];
extern const char _vt$16WeaponVacuumSuck[];
extern const char _vt$18WeaponFireMatching[];
extern const char _vt$13WeaponPullOut[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

WeaponStates *func_L11_112E78(WeaponStates *self)
{
    InitState(&self->noWeapon, _vt$8NoWeapon);
    InitState(&self->weaponCreate, _vt$12WeaponCreate);
    InitState(&self->weaponIdle, _vt$10WeaponIdle);
    InitState(&self->weaponFire, _vt$10WeaponFire);
    InitState(&self->weaponIdleMatching, _vt$18WeaponIdleMatching);
    InitState(&self->weaponVacuumSuck, _vt$16WeaponVacuumSuck);
    InitState(&self->weaponFireMatching, _vt$18WeaponFireMatching);
    InitState(&self->weaponPullOut, _vt$13WeaponPullOut);
    __12StateMachine(&self->machine);
    return self;
}
