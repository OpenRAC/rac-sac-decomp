/* Begin__22Lvl07Camera_Suspicious -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the flag bytes on the camera's actor and its substate block, clears
 * a counter word in the machine and changes to the first substate.
 *
 * Adapted from rac-sac-decomp src/levels/10_carnival/Begin__23KingpinState_Suspicious.c.
 */

extern void ChangeSubstate__22Lvl07Camera_SuspiciousUi(char *self, unsigned int substate);

void Begin__22Lvl07Camera_Suspicious(char *self)
{
    char *machine;
    char *counters;
    char *actor;
    char *data;
    char *half;

    machine = *(char **)(self + 0x4);
    actor = *(char **)(machine + 0x10);
    counters = *(char **)(machine + 0xC);
    data = *(char **)(actor + 0x58);
    half = *(char **)(actor + 0x54);
    *(unsigned char *)(data + 0x6C) = 1;
    *(int *)(counters + 0x4) = 0;
    *(unsigned char *)(*(char **)(half + 0x38) + 0x45) = 1;
    ChangeSubstate__22Lvl07Camera_SuspiciousUi(self, 0);
}
