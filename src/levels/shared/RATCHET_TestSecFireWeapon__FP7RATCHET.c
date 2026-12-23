/* RATCHET_TestSecFireWeapon__FP7RATCHET -- 1788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the secondary animation of the right arm for the weapon in hand, and
 * the arm angles and weapon visibility that go with its current mode and state.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char unk_45;                   /* 0x45 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x344];
    int gadget;                             /* 0x344 */
    char pad_348[0x29];
    unsigned char gadgetInHand;             /* 0x371 */
    char pad_372[0xE];
    float lowerDelay;                       /* 0x380 */
    float raiseDelay;                       /* 0x384 */
    char pad_388[0x2C];
    Moby *weapon;                           /* 0x3B4 */
    char pad_3B8[4];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x18];
    int armAnim;                            /* 0x3D8 */
    char pad_3DC[8];
    int armJoint;                           /* 0x3E4 */
    char pad_3E8[0xC];
    unsigned char armAnimActive;            /* 0x3F4 */
    char pad_3F5[0xFF];
    float unk_4F4;                          /* 0x4F4 */
    char pad_4F8[4];
    float unk_4FC;                          /* 0x4FC */
    char pad_500[0xC];
    float unk_50C;                          /* 0x50C */
    char pad_510[4];
    float unk_514;                          /* 0x514 */
    char pad_518[0x10];
    float unk_528;                          /* 0x528 */
    char pad_52C[0x588];
    short state;                            /* 0xAB4 */
    short prevState;                        /* 0xAB6 */
} RATCHET;

#define DEG_TO_RAD(degrees) ((degrees) * 3.14159265f / 180.0f)

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *self);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *self);
extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(RATCHET *self, unsigned int anim, unsigned int nextAnim, unsigned int joint, float frame, float blend);

static __inline__ int IsUsingGadget(RATCHET *self)
{
    return self->gadget != 1;
}

/* The flag is kept in a wide integer; only its low byte is meaningful. */
static __inline__ long long IsGadgetInHand(RATCHET *self)
{
    long long inHand = 0;

    if (self->gadgetInHand) {
        inHand = IsUsingGadget(self);
    }
    return inHand & 0xFF;
}

/* Lowers the arm for a few frames, then holds the two-handed aim. */
static __inline__ void AimTwoHanded(RATCHET *self)
{
    self->raiseDelay = 10.0f;
    if (self->lowerDelay != 0.0f) {
        self->lowerDelay -= 1.0f;
        if (self->lowerDelay < 0.0f) {
            self->lowerDelay = 0.0f;
        }
        SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0xFFFF, 0xFFFF, 0x34, 0.0f, 0.1f);
    } else if (self->armJoint == 0x34 || self->armAnim != 0x4C || !self->armAnimActive) {
        SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x4C, 0xFFFF, 2, 0.0f, 0.1f);
    }
}

static __inline__ void ResetArmDelays(RATCHET *self)
{
    self->raiseDelay = 10.0f;
    self->lowerDelay = 10.0f;
}

static __inline__ void ClearWeaponFade(RATCHET *self)
{
    Moby *weapon = self->weapon;

    if (weapon && weapon->unk_45 >= 4 && weapon->unk_45 < 0xFE) {
        weapon->unk_45 = 0;
    }
}

void RATCHET_TestSecFireWeapon__FP7RATCHET(RATCHET *self)
{
    if (self->weapon) {
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3) {
            AimTwoHanded(self);
        } else if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 5) {
            if (self->armJoint == 0x34 || (self->armAnim != 0x5B && self->armAnim != 0x59) || !self->armAnimActive) {
                SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x5B, 0xFFFF, 2, 0.0f, 0.1f);
            }
        } else if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 6) {
            AimTwoHanded(self);
        } else if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 0x11) {
            SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0xFFFF, 0xFFFF, 0x34, 0.0f, 0.1f);
        } else if (self->armJoint == 2 || !self->armAnimActive) {
            self->lowerDelay = 10.0f;
            if (self->raiseDelay != 0.0f) {
                self->raiseDelay -= 1.0f;
                if (self->raiseDelay < 0.0f) {
                    self->raiseDelay = 0.0f;
                }
                SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0xFFFF, 0xFFFF, 0x34, 0.0f, 0.1f);
            } else {
                SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0, 0xFFFF, 0x34, 0.0f, 0.1f);
            }
        } else {
            ResetArmDelays(self);
        }
    } else {
        ResetArmDelays(self);
    }

    if (self->weapon && IsGadgetInHand(self)
        && (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 2 || WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3)
        && self->state == 1) {
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3) {
            SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x4C, 0xFFFF, 2, 0.0f, 0.1f);
        } else {
            SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x5B, 0xFFFF, 0x34, 0.0f, 0.1f);
        }
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3) {
            self->unk_528 = DEG_TO_RAD(-5.0f);
        } else {
            self->unk_528 = DEG_TO_RAD(30.0f);
        }
    } else {
        self->unk_528 = 0.0f;
    }

    if (self->weapon && IsGadgetInHand(self)) {
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 2
            && WEAPON_GetCurrWeapState__FP6PLAYER(self) == 4
            && self->prevState != 0x15 && self->state != 0x15 && self->anim != 0x19) {
            if (self->anim != 0x1A) {
                self->unk_4F4 = DEG_TO_RAD(50.0f);
                self->unk_4FC = 0.0f;
            }
            ClearWeaponFade(self);
        }
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 3
            && (WEAPON_GetCurrWeapState__FP6PLAYER(self) == 8 || WEAPON_GetCurrWeapState__FP6PLAYER(self) == 9)
            && self->prevState != 0x31 && self->state != 0x31 && self->anim != 0x48) {
            ClearWeaponFade(self);
        }
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 4
            && WEAPON_GetCurrWeapState__FP6PLAYER(self) == 5
            && self->prevState != 0x1C && self->state != 0x1C && self->anim != 0x27) {
            SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x28, 0, 0x34, 0.0f, 0.1f);
            ClearWeaponFade(self);
        }
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 5
            && (WEAPON_GetCurrWeapState__FP6PLAYER(self) == 6 || WEAPON_GetCurrWeapState__FP6PLAYER(self) == 4)
            && self->prevState != 0x3D && self->state != 0x3D && self->anim != 0x59) {
            if (self->anim != 0x5A) {
                if (WEAPON_GetCurrWeapState__FP6PLAYER(self) == 6) {
                    self->unk_50C = DEG_TO_RAD(-50.0f);
                    self->unk_514 = 0.0f;
                } else {
                    self->unk_4F4 = DEG_TO_RAD(50.0f);
                    self->unk_4FC = 0.0f;
                }
            }
            ClearWeaponFade(self);
        }
        if (WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 8) {
            if (WEAPON_GetCurrWeapState__FP6PLAYER(self) == 0xA) {
                if (self->anim != 0x4E && self->prevState != 0x36 && self->state != 0x36 && self->armAnim != 0x4E) {
                    SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x4E, 0xFFFF, 0x34, 0.0f, 0.1f);
                }
            } else if (self->armAnim == 0x4E) {
                SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0xFFFF, 0xFFFF, 0x34, 0.0f, 0.1f);
            }
        }
    }
}
