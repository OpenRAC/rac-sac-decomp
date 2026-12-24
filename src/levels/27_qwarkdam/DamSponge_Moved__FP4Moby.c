/* DamSponge_Moved__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the navigation of the sponge where its owner is now.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate {
    char pad_00[0x34];
} Navigate;

typedef struct DamSpongeState {
    char pad_00[0x18];
    Navigate navigate;              /* 0x18 */
} DamSpongeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    DamSpongeState *state;          /* 0x58 */
} Moby;

extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *navigate, VEC4 *position);

void DamSponge_Moved__FP4Moby(Moby *self)
{
    DamSpongeState *state = self->state;

    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(&state->navigate, &self->pos);
}
