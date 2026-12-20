/* func_L01_1820C0 -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows or hides the mesh groups of the two gun mobies held by the player.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_069420.c. */
extern unsigned short PLAYER_GetGunMeshGroupVisibility__FP6PLAYER(char *object);

void func_L01_1820C0(char *object, long enabled)
{
    char *first = *(char **)(object + 0x3B4);
    if (first != 0) {
        if (enabled != 0)
            *(unsigned short *)(first + 0x74) = PLAYER_GetGunMeshGroupVisibility__FP6PLAYER(object);
        else
            *(unsigned short *)(first + 0x74) = 0xFFFF;
    }
    first = *(char **)(object + 0x3B8);
    if (first != 0) {
        if (enabled != 0)
            *(unsigned short *)(first + 0x74) = PLAYER_GetGunMeshGroupVisibility__FP6PLAYER(object);
        else
            *(unsigned short *)(first + 0x74) = 0xFFFF;
    }
}
