/* GadgetBotElevator_Term__FP4Moby -- 116 bytes. LEVEL4.REL 0x0F09B0 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 29 words differ.
 * The control flow and calls match. The grid base address and the slot byte
 * (loaded and multiplied by the cell size) are held in swapped temporary
 * registers, so the final address add has its operands in the opposite
 * order. Mismatch class: register allocation.
 *
 * Terminal routine for the elevator: removes its entry from the dynamic
 * world grid if it has one, then stops and clears its positional sound.
 *
 * Reopen when the declaration of the dynamic grid (element type and size)
 * or a sibling function that indexes the same grid is available, since
 * every pointer-arithmetic form tried here gives the same allocation and
 * the real element type may differ from the padded placeholder.
 */
typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct Rec {
    unsigned short id;          /* 0x00 */
    char pad_02;
    unsigned char slot;         /* 0x03 */
    char pad_04[0x8];
    unsigned int sound;         /* 0x0C */
} Rec;

typedef struct Moby {
    char pad_00[0x58];
    Rec *rec;                   /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *g, int id);
extern void SOUND_StopPositionalSound__FUib(unsigned int sound, int now);

void GadgetBotElevator_Term__FP4Moby(Moby *self)
{
    Rec *r = self->rec;
    WorldGrid *slot = G_dynaGrid;
    slot += r->slot;

    if (r->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(slot, r->id);
        r->id = 0xFFFF;
    }
    if (r->sound != 0) {
        SOUND_StopPositionalSound__FUib(r->sound, 1);
        r->sound = 0;
    }
}
