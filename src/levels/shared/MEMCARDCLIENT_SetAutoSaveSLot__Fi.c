/* MEMCARDCLIENT_SetAutoSaveSLot__Fi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the slot used by the automatic save, or none for a negative number, while the
 * client's data is locked. Fails for a slot that does not exist.
 */

typedef struct MutexTracker {
    char pad_00[0x8];
} MutexTracker;

typedef struct MemCardClient {
    int mutex;                      /* 0x000 */
    char pad_004[0x10C];
    int autoSaveSlot;               /* 0x110 */
} MemCardClient;

extern MemCardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);

int MEMCARDCLIENT_SetAutoSaveSLot__Fi(int slot)
{
    MutexTracker lock;

    if (D_FE_00108AC8 == 0)
        return 0;
    if (slot >= 6)
        return 0;
    if (slot < 0)
        slot = -1;
    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex);
    D_FE_00108AC8->autoSaveSlot = slot;
    _$_12MutexTracker(&lock, 2);
    return 1;
}
