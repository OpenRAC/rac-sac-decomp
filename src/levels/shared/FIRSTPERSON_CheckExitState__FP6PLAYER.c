/* FIRSTPERSON_CheckExitState__FP6PLAYER -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_06AA08.c.
 *
 * When the player's state word at offset 0x61C is 4, first person is exited
 * and 1 is returned. Otherwise the result is whether the state is 5.
 */

typedef struct PLAYER {
    char pad[0x61C];
    int state;
} PLAYER;

extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *self, int flag);

int FIRSTPERSON_CheckExitState__FP6PLAYER(PLAYER *self)
{
    int state = self->state;
    if (state == 4) {
        FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
        return 1;
    }
    return state == 5;
}
