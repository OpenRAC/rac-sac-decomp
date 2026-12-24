/* BoltThief_ModAccuracy__FP4MobyUib -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the accuracy of the bolt thief by the step of the given attack
 * when the attack hit the player.
 */

typedef struct BoltThiefState {
    char pad_00[0xB8];
    float accuracy;                 /* 0xB8 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x58];
    BoltThiefState *state;          /* 0x58 */
} Moby;

extern const float D_L16_002B7A50[];

void BoltThief_ModAccuracy__FP4MobyUib(Moby *self, unsigned int attack, int hit)
{
    BoltThiefState *state = self->state;

    if (hit)
        state->accuracy += D_L16_002B7A50[attack];
}
