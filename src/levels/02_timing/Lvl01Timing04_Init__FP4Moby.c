/* Lvl01Timing04_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Re-initialises the moby's link table: three links from the link pointer
 * upward, then three more at +0x0C, +0x10 and +0x14. Clears the state word
 * and the flag byte of the moby's data block, then returns 1.
 *
 * Adapted from rac-sac-decomp src/levels/19_foundry/Lvl07FallingWaves_FixLinks__FP4Moby.c.
 */

struct MobyLink {
    int word;
};

struct Lvl01Timing04Data {
    int word00;                 /* 0x00 */
    char pad_04[0xB0 - 0x04];
    unsigned char flagB0;       /* 0xB0 */
};

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *links;       /* 0x54 */
    struct Lvl01Timing04Data *data; /* 0x58 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);

int Lvl01Timing04_Init__FP4Moby(struct Moby *self)
{
    unsigned char *base;
    struct MobyLink *p;
    unsigned int i;
    struct Lvl01Timing04Data *data;

    base = self->links;
    data = self->data;
    p = (struct MobyLink *)base;
    for (i = 0; i < 3; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(p, 0);
        p++;
    }
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(base + 0x0C), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(base + 0x10), 0);
    MOBY_InitMobyLink__FP8MobyLinkb((struct MobyLink *)(base + 0x14), 0);
    data->flagB0 = 0;
    data->word00 = 0;
    return 1;
}
