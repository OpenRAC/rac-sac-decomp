/* Lvl01Timing05_Init__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises four link entries of the moby's link table and clears the
 * runtime state, then reports success.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/DanceRoseEvent_Init__FP4Moby.c.
 */
struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

struct Runtime {
    int state;      /* +0x00 */
    int field4;     /* +0x04 */
};

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;       /* +0x54 */
    struct Runtime *runtime_data;   /* +0x58 */
};

int Lvl01Timing05_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links;
    struct Runtime *runtime;

    links = moby->link_data;
    runtime = moby->runtime_data;
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x10), 0);
    runtime->state = 0;
    runtime->field4 = 0;
    return 1;
}
