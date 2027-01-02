/* ThrowTieWeapon_Update__FP4Mobyf -- 540 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the throwing tie weapon: keeps a tie in the hand while there is ammunition,
 * throws it when the fire button is pressed and returns to rest after the throw.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x05];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    struct ThrowTieWeaponState *state; /* 0x58 */
    char pad_5C[0x08];
    int flags;                      /* 0x64 */
    char pad_68[0x08];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
    char pad_268[0x100];
    int unk_368;                    /* 0x368 */
} PLAYER;

typedef struct ThrowTieWeaponState {
    PLAYER *owner;                  /* 0x00 */
    Moby *tie;                      /* 0x04 */
} ThrowTieWeaponState;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
                                                const MATRIX4 *matrix, int mode);
extern int CLANK_IsCatchingThrowTie__FP6PLAYER(PLAYER *player);
extern int CLANK_IsDisguised__FP6PLAYER(PLAYER *player);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int ThrowTie_Fire__FP6PLAYERP4Moby(PLAYER *player, Moby *tie);
extern void ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(PLAYER *player, Moby *tie,
                                                           const VEC3 *direction, int flag,
                                                           VEC3 *velocity);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);

void ThrowTieWeapon_Update__FP4Mobyf(Moby *self, float dt)
{
    ThrowTieWeaponState *state = self->state;
    PLAYER *player = state->owner;

    switch (self->mode) {
    case 0:
        if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player)) {
            if (state->tie == 0) {
                state->tie = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x422D8F0B, 0x422D8F0B, &self->matrix, 0);
            }
            if (state->tie != 0) {
                if (!CLANK_IsCatchingThrowTie__FP6PLAYER(player) && !CLANK_IsDisguised__FP6PLAYER(player)) {
                    state->tie->flags &= ~0x20;
                } else {
                    state->tie->flags |= 0x20;
                }
            }
            self->timer += 1.0f / 25.0f;
            if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) ||
                (pGV->unk_42 != 0 && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200))) {
                if ((player->abilities & 0x20) && self->timer >= 1.25f) {
                    ThrowTie_Fire__FP6PLAYERP4Moby(player, state->tie);
                    self->mode = 13;
                    self->phase = 0;
                    self->timer = 0.0f;
                }
            }
        }
        break;
    case 13:
        self->timer += 1.0f / 25.0f;
        if (self->phase == 0) {
            if (state->tie != 0 && self->timer >= 7.0f / 30.0f) {
                ThrowTie_Release__FP6PLAYERP4MobyPC4VEC3bP4VEC3(player, state->tie, 0, 0, 0);
                state->tie = 0;
                self->phase = 1;
            }
        } else if (self->phase == 1) {
            if (self->timer >= MOBY_GetMobyAnimDuration__FPC4MobyUi(player->moby, 12)) {
                self->mode = 0;
                player->unk_368 = 0;
                self->timer = 0.0f;
            }
        }
        break;
    }
}
