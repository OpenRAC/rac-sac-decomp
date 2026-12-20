/* Level08SuperMidgeHappyFunTimeController_FixLinks__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the trigger link and the two moby links of the super midge
 * controller, then sets up its moby link array from the link block at 0x54.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/CasinoTourist_FixLinks__FP4Moby.c.
 */
typedef struct Level08Moby {
    char pad_00[0x54];
    char *link_data;            /* 0x54 */
} Level08Moby;

extern void MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern void MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(void *links, unsigned int count);

void Level08SuperMidgeHappyFunTimeController_FixLinks__FP4Moby(Level08Moby *self)
{
    char *links = self->link_data;

    MOBY_InitTriggerLink__FP11TriggerLink(links);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x4, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(links + 0x8, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(links + 0xC, 0xD);
}
