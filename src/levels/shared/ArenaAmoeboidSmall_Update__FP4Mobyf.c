/* ArenaAmoeboidSmall_Update__FP4Mobyf -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the object's linked record when its flags have bit 1 or 2 set, then
 * runs the state machine update on the object's state block.
 *
 * Adapted from rac5-sm-decomp src/levels/19_multiplayer_04/LEVEL_19_15AD08.c.
 */

extern void Update__17ArenaStateMachinef(char *machine, float f);

void ArenaAmoeboidSmall_Update__FP4Mobyf(char *object, float f)
{
    char *state = *(char **)(object + 0x58);
    char *link = *(char **)(state + 0x280);

    if (link != 0 && (*(unsigned int *)(link + 0x64) & 6) != 0) {
        *(int *)(state + 0x280) = 0;
    }
    Update__17ArenaStateMachinef(state + 0x50, f);
}
