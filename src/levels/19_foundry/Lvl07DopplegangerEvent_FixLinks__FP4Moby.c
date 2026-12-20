/* Lvl07DopplegangerEvent_FixLinks__FP4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the object's links: two trigger links, two mobys links, then four
 * more mobys links taken from a run of consecutive slots starting at offset
 * 0x10 of the link block.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/SensorDog_FixLinks__FP4Moby.c
 * (link-resolution shape only).
 */

struct MobyLink;
struct TriggerLink;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

struct DopMoby {
    unsigned char pad_00[0x54];
    unsigned char *links;       /* 0x54 */
};

void Lvl07DopplegangerEvent_FixLinks__FP4Moby(struct DopMoby *object)
{
    unsigned char *links;
    unsigned char *p;
    unsigned int i;

    links = object->links;
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)links);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(links + 0x4));
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0xC), 0);

    p = links + 0x10;
    i = 0;
    do {
        MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)p, 0);
        i++;
        p += 4;
    } while (i < 4);
}
