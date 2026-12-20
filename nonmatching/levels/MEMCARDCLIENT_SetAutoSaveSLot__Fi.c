/* MEMCARDCLIENT_SetAutoSaveSLot__Fi -- 120 bytes. FE.REL 0x067758 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x46; 2 of 30 words differ.
 * Register allocation of the reloaded client pointer. After the lock
 * constructor call, retail loads the global into $v1 and stores the slot
 * through it, while the attempt uses $v0 for the reload and the store base.
 * Nothing else differs.
 *
 * Stores an auto-save slot index into the memory card client under a scoped
 * mutex. Slots of 6 or above are refused, slots below -1 are clamped to -1,
 * and it returns 1 if stored and 0 otherwise.
 *
 * Reopen with the store written directly through the global with no inner
 * block or client local, and the clamp written as a conditional expression.
 * The sibling HasRcp1SmSave has the same reload mismatch with no resolution
 * recorded, so it is not yet a reference.
 */
struct MutexTracker {
    unsigned char pad[8];
};

struct MemcardClient {
    int head;                   /* 0x000 */
    unsigned char pad004[0x10C];
    int autoSaveSlot;           /* 0x110 */
};

extern struct MemcardClient *D_FE_00108AC8;
extern void __12MutexTrackeri(struct MutexTracker *self, int value);
extern void _$_12MutexTracker(struct MutexTracker *self, int in_charge);

int MEMCARDCLIENT_SetAutoSaveSLot__Fi(int slot)
{
    struct MutexTracker tracker;

    if (D_FE_00108AC8 == 0) {
        return 0;
    }
    if (slot >= 6) {
        return 0;
    }
    if (!(slot > -1)) {
        slot = -1;
    }
    __12MutexTrackeri(&tracker, D_FE_00108AC8->head);
    {
        struct MemcardClient *client = D_FE_00108AC8;

        client->autoSaveSlot = slot;
    }
    _$_12MutexTracker(&tracker, 2);
    return 1;
}
