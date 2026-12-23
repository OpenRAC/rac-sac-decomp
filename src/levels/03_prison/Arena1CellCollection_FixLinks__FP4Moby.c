/* Arena1CellCollection_FixLinks__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two sets of moby links in the parameters of the collection.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                             /* 0x00 */
} MobyLink;

typedef struct Arena1CellCollectionParams {
    MobyLink cells[18];                     /* 0x00 */
    MobyLink links[18];                     /* 0x48 */
} Arena1CellCollectionParams;

struct Moby {
    char pad_00[0x54];
    Arena1CellCollectionParams *params;     /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);

void Arena1CellCollection_FixLinks__FP4Moby(Moby *self)
{
    Arena1CellCollectionParams *params = self->params;
    MobyLink *cells = params->cells;
    MobyLink *links = params->links;
    unsigned int i;

    for (i = 0; i < 18; i++) {
        MOBY_InitMobyLink__FP8MobyLinkb(&cells[i], 0);
        MOBY_InitMobyLink__FP8MobyLinkb(&links[i], 0);
    }
}
