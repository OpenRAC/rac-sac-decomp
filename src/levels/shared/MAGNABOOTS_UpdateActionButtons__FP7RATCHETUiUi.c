/* MAGNABOOTS_UpdateActionButtons__FP7RATCHETUiUi -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the next substate from the buttons: first person view, wrench swing
 * or jump; otherwise fires the hypershot when it is held and has a target.
 */

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct Animation {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} Animation;

typedef struct Moby {
    char pad_00[0x48];
    Animation *anim;                        /* 0x48 */
} Moby;

typedef struct RATCHET {
    VEC4 right;                             /* 0x000 */
    VEC4 up;                                /* 0x010 */
    VEC4 forward;                           /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_040[0x6C];
    float velocity[4];                      /* 0x0AC */
    char pad_0BC[0x130];
    float gravity[4];                       /* 0x1EC */
    float groundNormal[4];                  /* 0x1FC */
    char pad_20C[0x54];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xE0];
    int unk_344;                            /* 0x344 */
    char pad_348[0x29];
    unsigned char hasWeapon;                /* 0x371 */
    char pad_372[0x01];
    unsigned char unk_373;                  /* 0x373 */
    char pad_374[0x40];
    Moby *weapon;                           /* 0x3B4 */
    char pad_3B8[0x04];
    int animation;                          /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short state;                   /* 0xAB6 */
    char pad_AB8[0x02];
    unsigned short substate;                /* 0xABA */
    char pad_ABC[0x24];
    int unk_AE0;                            /* 0xAE0 */
    char pad_AE4[0x24];
    int airborne;                           /* 0xB08 */
    char pad_B0C[0x1C4];
    float jumpVelocity[4];                  /* 0xCD0 */
    unsigned int nextSubstate;              /* 0xCE0 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;                  /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern int FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(RATCHET *player, unsigned int *held);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *player);
extern int Hypershot_GetTarget__FP4Moby(Moby *moby);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsWeaponReady(RATCHET *self)
{
    Bool ready;

    ready.value = self->hasWeapon && self->unk_344 != 1;
    return ready;
}

void MAGNABOOTS_UpdateActionButtons__FP7RATCHETUiUi(RATCHET *self, unsigned int pressed, unsigned int held)
{
    if (FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(self, &held)) {
        self->nextSubstate = 9;
    } else if (pressed & 0x20) {
        self->nextSubstate = 5;
    } else if ((pressed & 0x80) || (pGV->unk_42 != 0 && (pressed & 0x100))) {
        self->nextSubstate = 2;
        return;
    }
    if (self->weapon != 0 && IsWeaponReady(self).value) {
        int mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);

        WEAPON_GetCurrWeapState__FP6PLAYER(self);
        if (mode == 7 && (pressed & 0x40) && self->weapon != 0 && Hypershot_GetTarget__FP4Moby(self->weapon)) {
            self->state = 0x21;
            self->unk_373 = 1;
        }
    }
}
