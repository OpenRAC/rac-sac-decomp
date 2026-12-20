/* PirateSpawner_Term__FP4Moby -- 132 bytes. LEVEL23.REL 0x0D6948 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 33 words differ.
 * All instructions match retail except the grid base and pool index, which
 * are held in swapped registers (base in v1 and index in v0 in the attempt,
 * reversed in retail). Register allocation mismatch affecting the load,
 * multiply, add and call argument.
 *
 * Termination hook for a spawner: releases its grid entry (grid base plus
 * pool index times 0x68) if the handle is valid and invalidates the handle,
 * then stops its positional sound if the sound handle is valid and resets
 * that handle to the invalid value.
 *
 * Reopen by computing the grid entry address at the call inside the handle
 * branch, or by reading the pool index through a separately typed member,
 * since either changes which temporary the compiler names for the base and
 * the index. The same change is the first thing to try on the jump-pad
 * sibling, which has the identical swap.
 */
typedef struct {
    char pad_00[0x68];
} DynaGridEntry;

typedef struct {
    unsigned short handle;      /* 0x00 */
    char pad_02;
    unsigned char pool;         /* 0x03 */
    char pad_04[0x1C];
    unsigned int sound;         /* 0x20 */
} PirateRec;

typedef struct {
    char pad_00[0x58];
    PirateRec *rec;             /* 0x58 */
} PirateObj;

extern DynaGridEntry G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(DynaGridEntry *grid, int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

void PirateSpawner_Term__FP4Moby(PirateObj *self)
{
    PirateRec *rec = self->rec;
    DynaGridEntry *grid = &G_dynaGrid[rec->pool];

    if (rec->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rec->handle);
        rec->handle = 0xFFFF;
    }
    if (SOUND_IsHandleValid__FUi(rec->sound)) {
        SOUND_StopPositionalSound__FUib(rec->sound, 0);
        rec->sound = G_invalidSoundHandle;
    }
}
