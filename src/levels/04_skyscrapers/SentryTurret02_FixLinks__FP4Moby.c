/* SentryTurret02_FixLinks__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the trigger link and the moby links held in the turret's
 * link record: one trigger link, then the moby links from the record start.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/CardPlayerToken_FixLinks__FP4Moby.c.
 */

extern void MOBY_InitTriggerLink__FP11TriggerLink(void *link);
extern void MOBY_InitMobyLink__FP8MobyLinkb(void *link, int flag);

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;     /* 0x54 */
};

void SentryTurret02_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *base;
    unsigned char *link;
    int count;

    base = object->linkData;
    MOBY_InitTriggerLink__FP11TriggerLink(base);
    MOBY_InitMobyLink__FP8MobyLinkb(base + 4, 0);
    link = base + 8;
    count = 5;
    do {
        MOBY_InitMobyLink__FP8MobyLinkb(link, 0);
        count = count - 1;
        link = link + 4;
    } while (count >= 0);
}
