/* GBEmitter_Term__FP4Moby -- 132 bytes. LEVEL28.REL 0x0D2580 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 33 words differ.
 * Identical in structure to the retail body except that the grid base
 * address and the slot-times-0x68 product occupy swapped temporary
 * registers, which also flips the operand order of the final add. Class:
 * register allocation.
 *
 * Terminates an emitter object: releases its pooled grid entry if present,
 * then stops its positional sound and clears the handle when still valid.
 *
 * Reopen with the slot read after the id test or the grid expressed as an
 * indexed struct array, or when a sibling terminate function that matches
 * is available to copy the exact expression form from.
 */
typedef struct GBEmitterRec {
    unsigned short id;
    char pad2;
    unsigned char slot;
    char pad4[0x48];
    unsigned int sound;
} GBEmitterRec;
typedef struct GBEmitterMoby {
    char pad0[0x58];
    GBEmitterRec *rec;
} GBEmitterMoby;
extern char G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(void *grid, unsigned int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);
void GBEmitter_Term__FP4Moby(GBEmitterMoby *self)
{
    GBEmitterRec *rec;
    int slot;
    char *grid;
    rec = self->rec;
    slot = rec->slot;
    grid = G_dynaGrid;
    grid += slot * 0x68;
    if (rec->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rec->id);
        rec->id = 0xFFFF;
    }
    if (SOUND_IsHandleValid__FUi(rec->sound)) {
        SOUND_StopPositionalSound__FUib(rec->sound, 1);
        rec->sound = G_invalidSoundHandle;
    }
}
