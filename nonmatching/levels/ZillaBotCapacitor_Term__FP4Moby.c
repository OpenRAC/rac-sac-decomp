/* ZillaBotCapacitor_Term__FP4Moby -- 112 bytes. LEVEL5.REL 0x0D7FF0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 28 words differ.
 * Same instructions and values, but the register holding the grid base and
 * the one holding the slot offset are swapped relative to retail, which
 * also changes the registers used by the add and the argument copy.
 * Register allocation class.
 *
 * Terminates the capacitor object. It releases the grid entry held by the
 * object's record, if any, marks the record id as free, and stops the
 * record's positional sound if one is attached.
 *
 * Reopen with the grid slot computed inside the release branch, or with the
 * slot index expressed as array indexing of the grid, to change when the
 * base address is materialized.
 */
typedef struct {
    unsigned short id_00;
    unsigned char pad_02;
    unsigned char slot_03;
    char pad_04[0x4];
    unsigned int sound_08;
} Rec;

typedef struct {
    char pad_00[0x58];
    Rec *rec_58;
} Moby;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *g, int id);
extern void SOUND_StopPositionalSound__FUib(unsigned int snd, int flag);

void ZillaBotCapacitor_Term__FP4Moby(Moby *self)
{
    Rec *r;
    WorldGrid *slot;

    r = self->rec_58;
    slot = (WorldGrid *)(r->slot_03 * 0x68 + (int)G_dynaGrid);
    if (r->id_00 != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(slot, r->id_00);
        r->id_00 = 0xFFFF;
    }
    if (r->sound_08 != 0) {
        SOUND_StopPositionalSound__FUib(r->sound_08, 0);
    }
}
