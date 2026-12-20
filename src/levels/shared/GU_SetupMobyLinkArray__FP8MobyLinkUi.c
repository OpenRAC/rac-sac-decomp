/* GU_SetupMobyLinkArray__FP8MobyLinkUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises consecutive moby links until one fails or the count is reached,
 * and returns how many were set up.
 */

struct MobyLink {
    int handle; /* 0x0 */
};

extern int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int required);

unsigned int GU_SetupMobyLinkArray__FP8MobyLinkUi(struct MobyLink *links, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (!MOBY_InitMobyLink__FP8MobyLinkb(&links[i], 0)) {
            break;
        }
    }
    return i;
}
