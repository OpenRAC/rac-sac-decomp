/* Lvl07HeadManager_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the two mobies' links and copies a state word from the link block
 * into the runtime record; returns 1 when all links initialize, otherwise 0.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/DanceArmorEvent_Init__FP4Moby.c.
 */
struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct MobyLink *link);

struct Runtime {
    int state;
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;
    struct Runtime *runtime_data;
};

int Lvl07HeadManager_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    if (MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0) != 0
        && MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0) != 0
        && MOBY_InitTriggerLink__FP11TriggerLink((struct MobyLink *)(links + 0x4)) != 0) {
        runtime->state = *(int *)(links + 0x8);
        return 1;
    }
    return 0;
}
