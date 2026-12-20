/* PlayerChange_Init__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the object's links in their original order. The first three
 * links must resolve or the function returns 0; the remaining links are
 * resolved without checking. Returns 1 when all three checked links resolved.
 *
 * Adapted from rac-sac-decomp src/levels/29_base/Level10UberDoorLogic_FixLinks__FP4Moby.c.
 */

struct MobyLink;
struct TriggerLink;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct PCMoby {
    unsigned char reserved[0x54];
    unsigned char *link_data;   /* 0x54 */
};

int PlayerChange_Init__FP4Moby(struct PCMoby *object)
{
    unsigned char *links = object->link_data;

    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) == 0) {
        return 0;
    }
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0) == 0) {
        return 0;
    }
    if (MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x8)) == 0) {
        return 0;
    }
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0xC));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x20), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x24), 0);
    return 1;
}
