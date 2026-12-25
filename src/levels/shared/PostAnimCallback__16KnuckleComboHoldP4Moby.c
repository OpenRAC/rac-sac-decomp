/* PostAnimCallback__16KnuckleComboHoldP4Moby -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Outside first person, places the player's weapon on one bone of the posed moby and
 * the second weapon, if there is one, on another.
 */

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x3B4];
    Moby *weapon;                   /* 0x3B4 */
    Moby *secondWeapon;             /* 0x3B8 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct KnuckleComboHold {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtbl;               /* 0x08 */
    int phase;                      /* 0x0C */
} KnuckleComboHold;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out,
                                                            unsigned int bone, int unk_3,
                                                            int unk_4);

void PostAnimCallback__16KnuckleComboHoldP4Moby(KnuckleComboHold *self, Moby *moby)
{
    PLAYER *player = self->machine->player;

    if (!FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        if (player->weapon != 0) {
            MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->weapon->matrix, 0x20,
                                                            1, 0);
            if (player->secondWeapon != 0)
                MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &player->secondWeapon->matrix,
                                                                0x2A, 1, 0);
        }
    }
}
