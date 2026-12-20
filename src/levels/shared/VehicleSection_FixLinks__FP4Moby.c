/* VehicleSection_FixLinks__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the module's link flag, then initializes the moby links and the
 * trigger link of the vehicle section's link block.
 *
 * Adapted from rac-sac-decomp src/levels/22_graveyard/Level08FanController_FixLinks__FP4Moby.c.
 */

extern int D_L08_001F0808;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);
extern void MOBY_InitTriggerLink__FP11TriggerLink(void *link);

void VehicleSection_FixLinks__FP4Moby(void *self)
{
    char *links;

    D_L08_001F0808 = 0;
    links = *(char **)((char *)self + 0x54);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x4, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x8, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(links);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x10, 0);
}
