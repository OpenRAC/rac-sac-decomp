/* MISSION_UpdateMissionStates__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the state of every mission type from 1 to 32.
 */

extern void MISSION_UpdateMissionStates__FUi(unsigned int type);

void MISSION_UpdateMissionStates__Fv(void)
{
    unsigned int i;

    for (i = 1; i < 33; i++)
        MISSION_UpdateMissionStates__FUi(i);
}
