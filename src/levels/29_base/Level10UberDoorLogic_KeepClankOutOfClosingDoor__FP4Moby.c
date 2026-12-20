/* Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the door's controller is in state 4, clamps the active player's
 * position and target points to the door trigger's area so Clank stays out
 * of the closing door.
 */

extern char *g_pActivePlayer;
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(void *trigger, float *pos, float *out);

void Level10UberDoorLogic_KeepClankOutOfClosingDoor__FP4Moby(char *moby)
{
    char *priv = *(char **)(moby + 0x58);
    char *ctrl = *(char **)(moby + 0x54);
    unsigned char *state = *(unsigned char **)(ctrl + 0x1C);

    if (state[0x45] == 4) {
        char *player = g_pActivePlayer;

        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(priv, (float *)(player + 0x30), (float *)(player + 0x38));
    }
}
