/* DanceAcidEvent_Init__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the six mobylinks of the moby's link block and clears the
 * three runtime words of its event state.
 *
 * Adapted from rac-sac-decomp src/levels/07_countess/DanceChefEvent_Init__FP4Moby.c.
 */

struct MobyLink;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

typedef struct DanceAcidRuntime {
    int f00;                    /* 0x00 */
    char pad_04[4];
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
} DanceAcidRuntime;

struct Moby {
    unsigned char reserved_0[0x54];
    unsigned char *link_data;   /* 0x54 */
    DanceAcidRuntime *runtime;  /* 0x58 */
};

int DanceAcidEvent_Init__FP4Moby(struct Moby *moby)
{
    unsigned char *links = moby->link_data;
    DanceAcidRuntime *runtime = moby->runtime;

    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)links, 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x4), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x8), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0xC), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x10), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(links + 0x14), 0);
    runtime->f00 = 0;
    runtime->f08 = 0;
    runtime->f0C = 0;
    return 1;
}
