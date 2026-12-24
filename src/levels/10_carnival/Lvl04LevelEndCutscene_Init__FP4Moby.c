/* Lvl04LevelEndCutscene_Init__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the state of the cutscene that ends the level.
 */

typedef struct CutsceneState {
    float field_00;                 /* 0x00 */
    int field_04;                   /* 0x04 */
    unsigned char field_08;         /* 0x08 */
    unsigned char field_09;         /* 0x09 */
} CutsceneState;

typedef struct Moby {
    char pad_00[0x58];
    CutsceneState *state;           /* 0x58 */
} Moby;

int Lvl04LevelEndCutscene_Init__FP4Moby(Moby *self)
{
    CutsceneState *state = self->state;

    state->field_00 = 0.1f;
    state->field_08 = 0;
    state->field_09 = 0;
    state->field_04 = 0;
    return 1;
}
