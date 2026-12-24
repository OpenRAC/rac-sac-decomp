/* Arena3_Treehouse__FP4Moby -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the mode of the three linked treehouse objects to 2; returns 0.
 */

typedef struct TreehouseParams {
    int mode;                               /* 0x00 */
} TreehouseParams;

typedef struct Treehouse {
    char pad_00[0x54];
    TreehouseParams *params;                /* 0x54 */
} Treehouse;

typedef struct ControllerParams {
    char pad_00[0x7C];
    Treehouse *treehouses[3];               /* 0x7C */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;               /* 0x54 */
} Moby;

int Arena3_Treehouse__FP4Moby(Moby *self)
{
    ControllerParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 3; i++)
        params->treehouses[i]->params->mode = 2;
    return 0;
}
