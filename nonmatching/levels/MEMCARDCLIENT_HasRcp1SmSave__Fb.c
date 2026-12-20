/* MEMCARDCLIENT_HasRcp1SmSave__Fb -- 80 bytes. FE.REL 0x066770 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x26; 2 of 20 words differ.
 * Register allocation. After the lock constructor call the client pointer
 * global is reloaded, and retail puts the reloaded value in $v1 for the
 * short load, while the attempt uses $v0. Signed load and call order match.
 *
 * Takes the memory card mutex through a scoped lock, reads a signed short
 * flag word from the client state, and returns its low bit.
 *
 * Reopen by measuring the alternative divide-padding profile, which this
 * function has not yet been tried under, or by dropping the flags and
 * result locals so the return expression reads the field directly. The
 * sibling SetAutoSaveSLot shows the same reload mismatch, so whichever
 * change resolves one should be checked against the other.
 */
typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemCardClientState {
    int field_00;               /* 0x00 */
    char pad_04[0xBE];
    short field_C2;             /* 0xC2 */
} MemCardClientState;

extern MemCardClientState *D_FE_00108AC8;
extern void __12MutexTrackerib(MutexTracker *self, int mutex, int flag);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARDCLIENT_HasRcp1SmSave__Fb(int flag)
{
    MutexTracker lock;
    short flags;
    int result;

    __12MutexTrackerib(&lock, D_FE_00108AC8->field_00, flag);
    flags = D_FE_00108AC8->field_C2;
    result = flags & 1;
    _$_12MutexTracker(&lock, 2);
    return result;
}
