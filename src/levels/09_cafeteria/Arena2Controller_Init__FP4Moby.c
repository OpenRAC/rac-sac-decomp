/* Arena2Controller_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the arena controller: clears its state, sets the level and the movies
 * that belong to this arena and resets two of the skill point flags.
 */

typedef struct ArenaState {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} ArenaState;

typedef struct Moby {
    char pad_00[0x58];
    ArenaState *state;              /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;

extern void Arena_Init__FP4Moby(Moby *self);
extern void Arena_SetLevelToLoad__FUi(unsigned int level);
extern void Arena_SetEnterMovie__FUi(unsigned int movie);
extern void Arena_SetExitMovie__FUi(unsigned int movie);

int Arena2Controller_Init__FP4Moby(Moby *self)
{
    ArenaState *state = self->state;

    state->unk_00 = 0;
    state->unk_04 = 0;
    Arena_Init__FP4Moby(self);
    Arena_SetLevelToLoad__FUi(10);
    Arena_SetEnterMovie__FUi(2);
    Arena_SetExitMovie__FUi(15);
    g_skillPointTempData.unk_0D = 0;
    g_skillPointTempData.unk_0C = 0;
    return 1;
}
