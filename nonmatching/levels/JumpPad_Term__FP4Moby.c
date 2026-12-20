/* JumpPad_Term__FP4Moby -- 132 bytes. LEVEL4.REL 0x0FC038 (3 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 33 words differ.
 * Control flow, calls and the sound tail match retail. In the address
 * computation done before the first branch, the grid base address and the
 * pool-index product are held in swapped temporaries (v0 and v1), which
 * also changes the add and the argument move. Mismatch class is register
 * allocation.
 *
 * Releases the world-grid entry held by the object's record (if its handle
 * is valid), then, if the record's positional sound handle is valid, stops
 * that sound and resets the handle to the invalid value.
 *
 * Reopen with the entry address taken as the address of an element of a
 * typed grid array indexed by the pool byte, or computed lazily at the call
 * site, and compared against a matched sibling terminator that has the same
 * grid-release prologue; several multiply-and-add spellings have already
 * failed, so a sibling's working source is the missing evidence.
 */
typedef struct {
    char pad_00[0x68];
} DynaGridEntry;

typedef struct {
    unsigned short handle;      /* 0x00 */
    char pad_02;
    unsigned char pool;         /* 0x03 */
    char pad_04[8];
    unsigned int sound;         /* 0x0C */
} JumpPadRec;

typedef struct {
    char pad_00[0x58];
    JumpPadRec *rec;            /* 0x58 */
} JumpPadObj;

extern DynaGridEntry G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(DynaGridEntry *grid, int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

void JumpPad_Term__FP4Moby(JumpPadObj *self)
{
    JumpPadRec *rec = self->rec;
    DynaGridEntry *grid = (DynaGridEntry *)(rec->pool * sizeof(DynaGridEntry) + (char *)G_dynaGrid);

    if (rec->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rec->handle);
        rec->handle = 0xFFFF;
    }
    if (SOUND_IsHandleValid__FUi(rec->sound)) {
        SOUND_StopPositionalSound__FUib(rec->sound, 0);
        rec->sound = G_invalidSoundHandle;
    }
}
