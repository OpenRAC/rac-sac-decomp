/* func_L01_0C8C90 -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the weapon behaviour data of a character: its state machine and the
 * object of every weapon state it can be in.
 * Adapted from rac-sac-decomp src/levels/shared/func_L19_0D5420.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One weapon behaviour; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct WeaponStateData {
    StateMachine machine;                   /* 0x000 */
    State noWeapon;                         /* 0x014 */
    State create;                           /* 0x020 */
    State pullOut;                          /* 0x02C */
    char pad_38[0x4];
    State idle;                             /* 0x03C */
    char pad_48[0x4];
    State fire;                             /* 0x04C */
    char pad_58[0x4];
    State pullOutIfAmmo;                    /* 0x05C */
    char pad_68[0x4];
    State idleIfAmmo;                       /* 0x06C */
    char pad_78[0x4];
    State noAnimIfNoAmmo;                   /* 0x07C */
    char pad_88[0x4];
    State fireIfAmmo;                       /* 0x08C */
    char pad_98[0x4];
    State catchWeapon;                      /* 0x09C */
    char pad_A8[0x4];
    State pullOut2;                         /* 0x0AC */
    char pad_B8[0x4];
    State idle2;                            /* 0x0BC */
    char pad_C8[0x4];
    State fire2;                            /* 0x0CC */
    char pad_D8[0x4];
    State fireStreaming;                    /* 0x0DC */
    char pad_E8[0x4];
    State pullOut3;                         /* 0x0EC */
    char pad_F8[0x4];
    State idle3;                            /* 0x0FC */
    char pad_108[0x4];
    State fire3;                            /* 0x10C */
    char pad_118[0x4];
    State pullOut4;                         /* 0x11C */
    char pad_128[0x4];
    State idle4;                            /* 0x12C */
    char pad_138[0x4];
    State akimboPullOut;                    /* 0x13C */
    char pad_148[0x4];
    State akimboIdle;                       /* 0x14C */
    char pad_158[0x4];
    State knucklePunch;                     /* 0x15C */
    char pad_168[0x18];
    State knuckleComboPunch;                /* 0x180 */
    char pad_18C[0x18];
    State knuckleComboHold;                 /* 0x1A4 */
    char pad_1B0[0x4];
    State pullOut5;                         /* 0x1B4 */
    char pad_1C0[0x4];
    State idle5;                            /* 0x1C4 */
    char pad_1D0[0x4];
    State fire5;                            /* 0x1D4 */
    char pad_1E0[0x4];
    State pullOut6;                         /* 0x1E4 */
    char pad_1F0[0x4];
    State idle6;                            /* 0x1F4 */
    char pad_200[0x4];
    State fireStreaming3Part;               /* 0x204 */
    char pad_210[0x8];
    State pullOut7;                         /* 0x218 */
    char pad_224[0x4];
    State fire7;                            /* 0x228 */
    char pad_234[0x4];
    State idle7;                            /* 0x238 */
} WeaponStateData;

extern const char _vt$5State[];
extern const char _vt$8NoWeapon[];
extern const char _vt$12WeaponCreate[];
extern const char _vt$13WeaponPullOut[];
extern const char _vt$10WeaponIdle[];
extern const char _vt$10WeaponFire[];
extern const char _vt$19WeaponPullOutIfAmmo[];
extern const char _vt$16WeaponIdleIfAmmo[];
extern const char _vt$20WeaponNoAnimIfNoAmmo[];
extern const char _vt$11WeaponCatch[];
extern const char _vt$19WeaponFireStreaming[];
extern const char _vt$19WeaponAkimboPullOut[];
extern const char _vt$16WeaponAkimboIdle[];
extern const char _vt$12KnucklePunch[];
extern const char _vt$17KnuckleComboPunch[];
extern const char _vt$16KnuckleComboHold[];
extern const char _vt$24WeaponFireStreaming3Part[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

WeaponStateData *func_L01_0C8C90(WeaponStateData *self)
{
    __12StateMachine(&self->machine);
    InitState(&self->noWeapon, _vt$8NoWeapon);
    InitState(&self->create, _vt$12WeaponCreate);
    InitState(&self->pullOut, _vt$13WeaponPullOut);
    InitState(&self->idle, _vt$10WeaponIdle);
    InitState(&self->fire, _vt$10WeaponFire);
    InitState(&self->pullOutIfAmmo, _vt$19WeaponPullOutIfAmmo);
    InitState(&self->idleIfAmmo, _vt$16WeaponIdleIfAmmo);
    InitState(&self->noAnimIfNoAmmo, _vt$20WeaponNoAnimIfNoAmmo);
    InitState(&self->fireIfAmmo, _vt$10WeaponFire);
    InitState(&self->catchWeapon, _vt$11WeaponCatch);
    InitState(&self->pullOut2, _vt$13WeaponPullOut);
    InitState(&self->idle2, _vt$10WeaponIdle);
    InitState(&self->fire2, _vt$10WeaponFire);
    InitState(&self->fireStreaming, _vt$19WeaponFireStreaming);
    InitState(&self->pullOut3, _vt$13WeaponPullOut);
    InitState(&self->idle3, _vt$10WeaponIdle);
    InitState(&self->fire3, _vt$10WeaponFire);
    InitState(&self->pullOut4, _vt$13WeaponPullOut);
    InitState(&self->idle4, _vt$10WeaponIdle);
    InitState(&self->akimboPullOut, _vt$19WeaponAkimboPullOut);
    InitState(&self->akimboIdle, _vt$16WeaponAkimboIdle);
    InitState(&self->knucklePunch, _vt$12KnucklePunch);
    InitState(&self->knuckleComboPunch, _vt$17KnuckleComboPunch);
    InitState(&self->knuckleComboHold, _vt$16KnuckleComboHold);
    InitState(&self->pullOut5, _vt$13WeaponPullOut);
    InitState(&self->idle5, _vt$10WeaponIdle);
    InitState(&self->fire5, _vt$10WeaponFire);
    InitState(&self->pullOut6, _vt$13WeaponPullOut);
    InitState(&self->idle6, _vt$10WeaponIdle);
    InitState(&self->fireStreaming3Part, _vt$24WeaponFireStreaming3Part);
    InitState(&self->pullOut7, _vt$13WeaponPullOut);
    InitState(&self->fire7, _vt$10WeaponFire);
    InitState(&self->idle7, _vt$10WeaponIdle);
    return self;
}
