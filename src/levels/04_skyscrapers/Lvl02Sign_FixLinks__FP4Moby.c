/* Lvl02Sign_FixLinks__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two links of the sign; the number of links is a float constant.
 */

struct Moby;

typedef struct MobyLink {
    struct Moby *moby;
} MobyLink;

typedef struct Moby {
    char pad_00[0x54];
    MobyLink *links; /* 0x54 */
} Moby;

#define SIGN_LINK_COUNT 2.0f

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void Lvl02Sign_FixLinks__FP4Moby(Moby *self)
{
    MobyLink *links = self->links;
    unsigned int i;

    for (i = 0; i < SIGN_LINK_COUNT; i++)
        MOBY_InitMobyLink__FP8MobyLinkb(&links[i], 0);
}
