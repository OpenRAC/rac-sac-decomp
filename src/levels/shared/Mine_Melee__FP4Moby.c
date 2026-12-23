/* Mine_Melee__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update of a mine carried on the launcher for a melee attack: explodes it on the
 * first target it touches, otherwise refreshes its effects, level and mods.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct {
    Moby *launcher;             /* 0x000 */
    Moby *target;               /* 0x004 */
    char pad_08[0x3C - 8];
    float unk_3C;               /* 0x03C */
    unsigned int level;         /* 0x040 */
    char pad_44[4];
    unsigned char hasMod22;     /* 0x048 */
    unsigned char hasMod23;     /* 0x049 */
    char pad_4A[0x1D0 - 0x4A];
    unsigned int sound;         /* 0x1D0 */
} MineState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    MineState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[8];
    float timer;                /* 0x70 */
};

typedef struct {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
} GadgetData;

extern void Mine_UpdateMinePosition_Melee__FP4Moby(Moby *self);
extern Moby *MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(const VEC3 *center, float radius, int mask, int a3, int a4, int category, unsigned int flags);
extern void Mine_KillElectricEffects__FP4Moby(Moby *self);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MineLauncher_MeleeDetonate__FP4Moby(Moby *launcher);
extern void Mine_Detonate__FP4Mobyf(Moby *self, float radius);
extern void Mine_UpdateMeleeEffects__FP4Moby(Moby *self);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);

void Mine_Melee__FP4Moby(Moby *self)
{
    MineState *state = self->state;

    Mine_UpdateMinePosition_Melee__FP4Moby(self);
    if (MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi(&self->pos, 0.1f, 0x69, 1, 2, 1, 0) != 0) {
        Mine_KillElectricEffects__FP4Moby(self);
        MOBY_StopSound__FUi(state->sound);
        MineLauncher_MeleeDetonate__FP4Moby(state->launcher);
        Mine_Detonate__FP4Mobyf(self, 3.0f);
    } else {
        Mine_UpdateMeleeEffects__FP4Moby(self);
        state->level = GADGET_GetData__FUi(9)->level;
        state->hasMod22 = GADGET_IsModInstalled__FUiUi(9, 22);
        state->hasMod23 = GADGET_IsModInstalled__FUiUi(9, 23);
    }
}
