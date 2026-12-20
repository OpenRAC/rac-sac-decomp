/* TubeLeak_FixLinks__FP4Moby -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the moby's link block: the mobylink, its link array and the
 * trigger link, in that order.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VehicleTunnel_FixLinks__FP4Moby.c.
 */

typedef struct TubeLeakMoby {
    char pad_00[0x54];
    char *link_data;            /* 0x54 */
} TubeLeakMoby;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(void *link, int allow_missing);
extern void GU_SetupMobyLinkArray__FP8MobyLinkUi(void *links, unsigned int count);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(void *link);

void TubeLeak_FixLinks__FP4Moby(TubeLeakMoby *self)
{
    char *links = self->link_data;

    MOBY_InitMobyLink__FP8MobyLinkb(links, 0);
    GU_SetupMobyLinkArray__FP8MobyLinkUi(links + 0x8, 3);
    MOBY_InitTriggerLink__FP11TriggerLink(links + 0x14);
}
