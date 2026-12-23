/* ZillaBotCapacitor_Term__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the capacitor from its collision grid and stops its sound.
 */
typedef struct {
    unsigned short gridEntry;   /* 0x00 */
    unsigned char pad_02;
    unsigned char grid;         /* 0x03 */
    char pad_04[4];
    unsigned int sound;         /* 0x08 */
} CapacitorVars;

typedef struct {
    char pad_00[0x58];
    CapacitorVars *vars;        /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

static __inline__ void Release(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

void ZillaBotCapacitor_Term__FP4Moby(Moby *moby)
{
    CapacitorVars *vars = moby->vars;

    Release(&G_dynaGrid[vars->grid], &vars->gridEntry);
    if (vars->sound != 0) {
        SOUND_StopPositionalSound__FUib(vars->sound, 0);
    }
}
