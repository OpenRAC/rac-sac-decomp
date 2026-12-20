/* GBPillar_Term__FP4Moby -- 120 bytes. LEVEL28.REL 0x0D6318 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 30 words differ.
 * Control flow matches. The grid base and the pool index product are in
 * swapped temporaries, and the argument copy for the grid-release call and
 * the final add operand order follow that swap. Class: register allocation
 * in the grid address computation.
 *
 * Terminates a pillar object: releases its grid entry and clears the id
 * when it has one, then stops its positional sound if the sound handle
 * differs from the invalid handle.
 *
 * Reopen with the grid address computed by explicit pointer arithmetic on a
 * byte array (the form its two siblings use) rather than struct array
 * indexing, or with the pool byte read after the id load.
 */
typedef struct PillarRec {
    char pad_00[4];
    unsigned short id;          /* 0x04 */
    char pad_06;
    unsigned char pool;         /* 0x07 */
    char pad_08[8];
    unsigned int sound;         /* 0x10 */
} PillarRec;

typedef struct PillarMoby {
    char pad_00[0x58];
    PillarRec *rec;             /* 0x58 */
} PillarMoby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern int WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int flag);

void GBPillar_Term__FP4Moby(PillarMoby *moby)
{
    PillarRec *r;

    WorldGrid *grid;

    r = moby->rec;
    grid = &G_dynaGrid[r->pool];
    if (r->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, r->id);
        r->id = 0xFFFF;
    }
    if (r->sound != G_invalidSoundHandle) {
        SOUND_StopPositionalSound__FUib(r->sound, 1);
    }
}
