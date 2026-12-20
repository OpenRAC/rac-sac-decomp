/* ArenaMolotovCocktail_Term__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Terminates an arena molotov cocktail: releases its landing position when
 * one is held, stops its sound and removes its trigger.
 */

typedef struct MolotovState {
    unsigned char pad_00[0x24];
    int field_24;                    /* 0x24 */
    void *field_28;                  /* 0x28 */
    unsigned char pad_2C[0x24];
    unsigned int field_50;           /* 0x50 */
} MolotovState;

typedef struct MolotovObj {
    unsigned char pad_00[0x58];
    MolotovState *state;             /* 0x58 */
} MolotovObj;

extern void ArenaMLP_RelaseLandingPos__FP4MobyUi(void *moby, unsigned int index);
extern void MOBY_StopSound__FUi(unsigned int sound);
extern void ArenaMolotovCocktail_RemoveTrigger__FP4Moby(void *moby);

void ArenaMolotovCocktail_Term__FP4Moby(void *self)
{
    MolotovState *state = ((MolotovObj *)self)->state;

    if (state->field_24 != -1) {
        if (state->field_28 != 0)
            ArenaMLP_RelaseLandingPos__FP4MobyUi(state->field_28, state->field_24);
    }
    MOBY_StopSound__FUi(state->field_50);
    ArenaMolotovCocktail_RemoveTrigger__FP4Moby(self);
}
