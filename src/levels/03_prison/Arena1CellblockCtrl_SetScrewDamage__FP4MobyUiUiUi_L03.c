/* Arena1CellblockCtrl_SetScrewDamage__FP4MobyUiUiUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the mode of the six screwlevators, one value for each of the three pairs.
 */

struct Moby;

typedef struct CellblockParams {
    struct Moby *screwlevators[6];  /* 0x00 */
} CellblockParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    CellblockParams *params;        /* 0x54 */
} Moby;

void Arena1CellblockCtrl_SetScrewDamage__FP4MobyUiUiUi(Moby *self, unsigned int first, unsigned int second,
    unsigned int third)
{
    CellblockParams *params = self->params;

    params->screwlevators[0]->mode = params->screwlevators[3]->mode = first;
    params->screwlevators[1]->mode = params->screwlevators[4]->mode = second;
    params->screwlevators[2]->mode = params->screwlevators[5]->mode = third;
}
