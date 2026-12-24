/* CanActivate__29HenchbotCarnival_ChargeAttack -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the henchbot charge when its cooldown is over, the player has the needed flag
 * and the target is within two and a half units on the ground.
 * The w of the target position is never read: the retail code itself stores it.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct PLR_FLAGS {
    unsigned int word[4];
} PLR_FLAGS;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x70 - 0x3C];
    float chargeCooldown;           /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotCarnival_ChargeAttack {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} HenchbotCarnival_ChargeAttack;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern PLR_FLAGS PLAYER_GetFlags__Fv(void);

int CanActivate__29HenchbotCarnival_ChargeAttack(HenchbotCarnival_ChargeAttack *self)
{
    Moby *moby = self->machine->moby;
    int result = 0;
    VEC4 target;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    target.w = 1.0f;
    if (moby->chargeCooldown <= 0.0f) {
        PLR_FLAGS flags = PLAYER_GetFlags__Fv();

        if (flags.word[0] & 2) {
            float dx = moby->pos.x - target.x;
            float dz = moby->pos.z - target.z;

            if (dx * dx + dz * dz < 6.25f)
                result = 1;
        }
    }
    return result;
}
