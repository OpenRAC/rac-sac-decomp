/* Arena_FinishFailCB__FPv -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback at the end of the failure sequence: puts the arena object into its
 * finished mode. An empty callback follows it.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
} Moby;

void Arena_FinishFailCB__FPv(void *data)
{
    Moby *self = data;

    self->mode = 11;
}

void func_L01_03F648(void)
{
}
