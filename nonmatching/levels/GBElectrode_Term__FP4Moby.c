/* GBElectrode_Term__FP4Moby -- 132 bytes. LEVEL28.REL 0x0D1900 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 33 words differ.
 * Control flow and the instruction sequence match. The grid base address
 * and the slot-times-0x68 product land in swapped temporary registers, so
 * the multiply operands and the final add operand order differ. Class:
 * register allocation.
 *
 * Terminates an electrode object: releases its entry in the dynamic world
 * grid if it holds one, then stops its positional sound and resets the
 * handle when the sound handle is still valid.
 *
 * Reopen with the grid indexed as an array of 0x68-byte structs (as the
 * pillar sibling does) while keeping the sound-validity call, or after one
 * of the sibling terminate functions with the same prologue matches and
 * shows the working form.
 */
typedef struct WorldGrid WorldGrid;
typedef struct GBElectrodeRec GBElectrodeRec;

struct GBElectrodeRec {
    char pad_00[4];
    unsigned short id;          /* 0x04: grid entry id, 0xFFFF when none */
    char pad_06;
    unsigned char slot;         /* 0x07: index into the grid table */
    char pad_08[0x14];
    unsigned int sound;         /* 0x1C: positional sound handle */
};

typedef struct Moby {
    char pad_00[0x58];
    GBElectrodeRec *rec;        /* 0x58 */
} Moby;

extern char G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int id);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, unsigned char flag);

void GBElectrode_Term__FP4Moby(Moby *self)
{
    GBElectrodeRec *rec;
    WorldGrid *grid;

    rec = self->rec;
    grid = (WorldGrid *)G_dynaGrid;
    grid = (WorldGrid *)((char *)grid + rec->slot * 0x68);
    if (rec->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rec->id);
        rec->id = 0xFFFF;
    }
    if (SOUND_IsHandleValid__FUi(rec->sound)) {
        SOUND_StopPositionalSound__FUib(rec->sound, 1);
        rec->sound = G_invalidSoundHandle;
    }
}
