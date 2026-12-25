/* GiantQwarkBlaster_strafeHackOff__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the strafe hack: sets the global field again if the hack had cleared it,
 * then clears the note of that.
 */

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42; /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_L05_00203410;

void GiantQwarkBlaster_strafeHackOff__Fv(void)
{
    if (D_L05_00203410)
        pGV->field_42 = 1;
    D_L05_00203410 = 0;
}
