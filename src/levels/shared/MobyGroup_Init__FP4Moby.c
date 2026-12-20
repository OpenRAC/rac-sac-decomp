/* MobyGroup_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the moby's link array from its group record; returns 1 and clears
 * the moby's state byte when the setup stored a nonzero result, else 0.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_191B88.c.
 */

extern unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(char *links, unsigned int n);

struct MobyGroupRec {
    char pad_00[0x2D];
    unsigned char b_2D;     /* 0x2D */
};

struct Moby {
    char pad_00[0x45];
    unsigned char b_45;     /* 0x45 */
    char pad_46[0xE];
    /* 0x54 */
};

int MobyGroup_Init__FP4Moby(struct Moby *self)
{
    struct MobyGroupRec *r = *(struct MobyGroupRec **)((char *)self + 0x54);

    r->b_2D = GU_SetupMobyLinkArray__FP8MobyLinkUi((char *)r, 11);
    if (r->b_2D == 0) {
        return 0;
    }
    self->b_45 = 0;
    return 1;
}
