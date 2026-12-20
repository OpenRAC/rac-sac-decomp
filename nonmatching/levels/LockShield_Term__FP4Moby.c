/* LockShield_Term__FP4Moby -- 132 bytes. LEVEL28.REL 0x0D92F8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 5 of 33 words differ.
 * Calls, branches and the sound tail match. In the pre-branch address
 * calculation, the grid base and the slot-times-0x68 product are in swapped
 * v0 and v1 temporaries, which swaps the operands of the add; its result
 * still lands in the same register, so the argument move is unchanged.
 * Mismatch class is register allocation.
 *
 * Releases the shield's pooled grid entry when its handle is valid, then,
 * if its positional sound handle is valid, stops that sound with the flag
 * set and resets the handle to the invalid value.
 *
 * Reopen with the grid taken as a typed array element indexed by the slot
 * byte, or after finding a matched sibling terminator with the same grid
 * release that shows the working spelling.
 */
typedef struct LockShieldRec {
    unsigned short id;          /* 0x00 */
    char pad2;                  /* 0x02 */
    unsigned char slot;         /* 0x03 */
    char pad4[0x20];            /* 0x04 */
    unsigned int sound;         /* 0x24 */
} LockShieldRec;

typedef struct LockShieldMoby {
    char pad0[0x58];            /* 0x00 */
    LockShieldRec *rec;         /* 0x58 */
} LockShieldMoby;

extern char G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(void *grid, unsigned int index);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int flag);

void LockShield_Term__FP4Moby(LockShieldMoby *self)
{
    LockShieldRec *rec;
    char *grid;

    rec = self->rec;
    grid = G_dynaGrid;
    grid += rec->slot * 0x68;
    if (rec->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, rec->id);
        rec->id = 0xFFFF;
    }
    if (SOUND_IsHandleValid__FUi(rec->sound)) {
        SOUND_StopPositionalSound__FUib(rec->sound, 1);
        rec->sound = G_invalidSoundHandle;
    }
}
