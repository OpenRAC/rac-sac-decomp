/* OperaButterflyVerse_Init__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the butterfly verse of the opera and resolves the moby it is linked to.
 * Returns whether that moby exists.
 */

struct MobyLink;

typedef struct Moby {
    char pad_00[0x54];
    struct MobyLink *link;          /* 0x54 */
} Moby;

typedef struct ButterflyVerse {
    Moby *moby;                     /* 0x00 */
} ButterflyVerse;

extern ButterflyVerse D_L18_002141F0;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int optional);

int OperaButterflyVerse_Init__FP4Moby(Moby *self)
{
    D_L18_002141F0.moby = self;
    return MOBY_InitMobyLink__FP8MobyLinkb(self->link, 0) != 0;
}
