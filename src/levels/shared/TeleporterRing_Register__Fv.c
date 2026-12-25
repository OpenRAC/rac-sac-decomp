/* TeleporterRing_Register__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills in the description of the teleporter ring's particle system and
 * registers it.
 */

typedef struct PAR_System {
    int words[8];                           /* 0x00 */
} PAR_System;

extern void func_L01_12D000(PAR_System *system);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);

void TeleporterRing_Register__Fv(void)
{
    PAR_System system;

    func_L01_12D000(&system);
    PAR_RegisterSystem__FPC10PAR_System(&system);
}
