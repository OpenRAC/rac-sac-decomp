/* RoboRatchet_EquipCrossbow__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the robot Ratchet its crossbow, replacing any other weapon it holds.
 */

struct MATRIX4;

typedef struct FinalBossAnim {
    char pad_00[0x24];
} FinalBossAnim;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    struct RoboRatchetState *state; /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct RoboRatchetState {
    char pad_00[0x58];
    FinalBossAnim anim;             /* 0x58 */
    char pad_7C[0x7C];
    Moby *weapon;                   /* 0xF8 */
} RoboRatchetState;

extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const struct MATRIX4 *matrix, int form);
extern void FinalBossAnim_SetSecondaryAnim__FP13FinalBossAnimP4MobyUiUi(FinalBossAnim *anim,
    Moby *moby, unsigned int id, unsigned int layer);

void RoboRatchet_EquipCrossbow__FP4Moby(Moby *self)
{
    RoboRatchetState *state = self->state;

    if (state->weapon != 0) {
        if (state->weapon->type->id == 0x6086A9FD)
            return;
        MOBY_DestroyMobyCompletely__FP4Mobyb(state->weapon, 1);
    }
    state->weapon = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x6086A9FD, 0x6086A9FD,
                                                      (const struct MATRIX4 *)self, 0);
    state->weapon->flags |= 0x20;
    FinalBossAnim_SetSecondaryAnim__FP13FinalBossAnimP4MobyUiUi(&state->anim, self, 6, 2);
}
