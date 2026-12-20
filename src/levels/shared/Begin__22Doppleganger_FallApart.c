/* Begin__22Doppleganger_FallApart -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the fall-apart timer, sets the visibility mask of the attached
 * moby, and begins the turn animation of the doppleganger.
 */

extern void ResetTimer__22Doppleganger_FallApart(char *self);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int flag);
extern void Begin__12PlayAnimTurn(char *self);

void Begin__22Doppleganger_FallApart(char *self)
{
    char *moby = *(char **)(*(char **)(self + 0x4) + 0x10);

    ResetTimer__22Doppleganger_FallApart(self);
    MOBY_SetGroupVisibilityMask__FPUsUcb((unsigned short *)(moby + 0x74), 5, 1);
    Begin__12PlayAnimTurn(self);
}
