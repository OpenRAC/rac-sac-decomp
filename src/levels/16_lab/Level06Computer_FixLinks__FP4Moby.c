/* Level06Computer_FixLinks__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the link records stored in the object's link block: four mobys links
 * and one trigger link are initialised, then the trigger and moby link arrays
 * are set up with three entries each.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/CasinoGuard_FixLinks__FP4Moby.c.
 */
struct Moby {
    unsigned char pad_00[0x54];
    unsigned char *link_data;   /* 0x54 */
};

struct MobyLink;
struct TriggerLink;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern void MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);
extern void GU_SetupTriggerLinkArray__FP11TriggerLinkUi(struct TriggerLink *links, unsigned int count);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(struct MobyLink *links, unsigned int count);

void Level06Computer_FixLinks__FP4Moby(struct Moby *moby)
{
    unsigned char *links = moby->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x18), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x1C), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x20), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x24));
    GU_SetupTriggerLinkArray__FP11TriggerLinkUi((struct TriggerLink *)links, 3);
    GU_SetupMobyLinkArray__FP8MobyLinkUi((struct MobyLink *)(links + 0xC), 3);
}
