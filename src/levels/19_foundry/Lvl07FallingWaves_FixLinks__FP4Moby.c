/* Lvl07FallingWaves_FixLinks__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Re-initialises the link table at the link pointer (eight entries), then the
 * single link at +0x40 and the trigger link at +0x44.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/SensorDog_FixLinks__FP4Moby.c.
 */

struct MobyLink {
    int word;
};
struct TriggerLink;

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *links;   /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

void Lvl07FallingWaves_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *base;
    struct MobyLink *p;
    unsigned int i;

    base = object->links;
    p = (struct MobyLink *)base;
    for (i = 0; i < 8; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(p, 0);
        p++;
    }
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(base + 0x40), 0);
    MOBY_InitTriggerLink__FP11TriggerLink((struct TriggerLink *)(base + 0x44));
}
