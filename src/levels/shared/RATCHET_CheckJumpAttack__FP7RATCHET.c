/* RATCHET_CheckJumpAttack__FP7RATCHET -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an attack from a jump: the melee button enters the jump attack, the
 * fire button asks the weapon in hand for its own state. Returns 1 when the
 * jump attack was started.
 */

typedef unsigned long long u64;

typedef struct RATCHET RATCHET;

typedef struct Controls {
    char pad_00[0x18];
    unsigned int pressed;       /* 0x18 */
} Controls;

struct RATCHET {
    char pad_00[0x80];
    Controls controls;          /* 0x80 */
    char pad_9C[0x260 - 0x9C];
    u64 flags;                  /* 0x260 */
    char pad_268[0x340 - 0x268];
    int (*jumpFire)(RATCHET *self, void *weapon, short *state); /* 0x340 */
    int weaponId;               /* 0x344 */
    char pad_348[0x373 - 0x348];
    unsigned char unk_373;      /* 0x373 */
    char pad_374[0x3B4 - 0x374];
    void *weapon;               /* 0x3B4 */
    char pad_3B8[0xAB6 - 0x3B8];
    short nextState;            /* 0xAB6 */
    char pad_AB8[0xAD8 - 0xAB8];
    float attackTimer;          /* 0xAD8 */
    char pad_ADC[0xB08 - 0xADC];
    int jumpPhase;              /* 0xB08 */
};

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altButtons;  /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *player, unsigned int weapon);
extern void PLAYER_UpdateMovement__FP6PLAYER(RATCHET *player);

static __inline__ unsigned char TickAttackTimer(RATCHET *self)
{
    if (self->attackTimer > 0.0f) {
        self->attackTimer -= 1.0f;
        return 1;
    }
    return 0;
}

int RATCHET_CheckJumpAttack__FP7RATCHET(RATCHET *self)
{
    Controls *controls = &self->controls;
    short state;

    if (self->attackTimer == 0.0f) {
        return 0;
    }
    if (self->flags & ((u64)0x8000 << 42)) {
        return 0;
    }
    if (self->jumpPhase == 1 || (self->jumpPhase == 2 && TickAttackTimer(self))) {
        if ((controls->pressed & 0x20) && !(self->flags & ((u64)0x8000 << 28)) && self->unk_373 == 0) {
            WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
            self->nextState = 0xE;
            PLAYER_UpdateMovement__FP6PLAYER(self);
            return 1;
        }
        if ((controls->pressed & 0x40) || (pGV->altButtons != 0 && (controls->pressed & 0x200))) {
            if (self->weaponId != 1 && self->jumpFire != 0
                && self->jumpFire(self, self->weapon, &state)) {
                self->nextState = state;
            }
        }
    }
    return 0;
}
