/* RATCHET_WeaponSelect__FP6PLAYER -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a pending weapon request: opens the quick select, queues the weapon
 * while the wrench is busy or makes it the next weapon. Without a request the
 * fire buttons bring back the last weapon and the melee button the wrench.
 *
 * The retail code tests the taken request against zero twice, once before
 * comparing it with the held weapon and once after.
 */
typedef struct {
    char pad_00[0x18];
    unsigned int buttons;           /* 0x18 */
} Controls;

typedef struct {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

typedef struct Moby Moby;

typedef struct {
    char pad_000[0x80];
    Controls controls;              /* 0x080 */
    char pad_09C[0x1C4];
    union {
        Moby *moby;                 /* 0x260 */
        unsigned long long flags;   /* the upper half holds the flags of 0x264 */
    } unk_260;
    char pad_268[0xDC];
    int weapon;                     /* 0x344 */
    int nextWeapon;                 /* 0x348 */
    int lastWeapon;                 /* 0x34C */
    int previousWeapon;             /* 0x350 */
    char pad_354[0x10];
    int requestedWeapon;            /* 0x364 */
    char pad_368[0x0B];
    unsigned char unk_373;          /* 0x373 */
    char pad_374[0x40];
    Moby *weaponMoby;               /* 0x3B4 */
} PLAYER;

#define WEAPON_WRENCH 1
#define WEAPON_LOCKED (1LL << 43)

/* Whether the player holds that weapon; no weapon is never held. */
#define IS_HOLDING(player, id) ((id) != 0 && (id) == (player)->weapon)

typedef struct {
    GlobalVars *ptr;
} GlobalVarsHolder;

extern GlobalVarsHolder pGV;

extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(unsigned int mode, unsigned char on, unsigned int arg);
extern int RATCHET_ValidStateToLeaveWrench__FP7RATCHET(PLAYER *self);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

void RATCHET_WeaponSelect__FP6PLAYER(PLAYER *self)
{
    Controls *controls;
    int request;
    unsigned int buttons;

    if (self->requestedWeapon == 0x17) {
        self->requestedWeapon = 0;
        PAUSEMODE_SetPauseMode__FUibT1(0x10, 0, 0);
        return;
    }
    if (self->unk_373) {
        self->requestedWeapon = 0;
        return;
    }
    controls = &self->controls;
    if (self->requestedWeapon != 0) {
        if ((IS_HOLDING(self, WEAPON_WRENCH) && !RATCHET_ValidStateToLeaveWrench__FP7RATCHET(self)) || (self->unk_260.flags & WEAPON_LOCKED)) {
            self->previousWeapon = self->lastWeapon;
            self->lastWeapon = self->requestedWeapon;
            self->requestedWeapon = 0;
            return;
        }
    }
    request = self->requestedWeapon;
    self->requestedWeapon = 0;
    if (!IS_HOLDING(self, request) && request != 0) {
        self->nextWeapon = request;
        return;
    }
    if (self->unk_260.flags & WEAPON_LOCKED)
        return;
    buttons = controls->buttons;
    if ((buttons & 0x40) || (pGV.ptr->altControls && (buttons & 0x200))) {
        if (IS_HOLDING(self, WEAPON_WRENCH) && self->weaponMoby != 0
            && RATCHET_ValidStateToLeaveWrench__FP7RATCHET(self)
            && MOBY_GetMobyAnim__FPC4Moby(self->weaponMoby) == 0)
            self->nextWeapon = self->lastWeapon;
    } else if ((buttons & 0x20) && !IS_HOLDING(self, WEAPON_WRENCH)) {
        self->nextWeapon = WEAPON_WRENCH;
    }
}
