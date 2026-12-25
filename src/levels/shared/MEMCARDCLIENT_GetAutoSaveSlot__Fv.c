/* MEMCARDCLIENT_GetAutoSaveSlot__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the auto save slot, read under the client mutex, or -1 when there is
 * no memory card client.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex;                  /* 0x000 */
    char pad_004[0xC8];
    unsigned int loadResult;    /* 0x0CC */
    char pad_0D0[0x40];
    int autoSaveSlot;           /* 0x110 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARDCLIENT_GetAutoSaveSlot__Fv(void)
{
    MutexTracker lock;
    int slot;

    if (D_FE_00108AC8 == 0) {
        return -1;
    }
    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex);
    slot = D_FE_00108AC8->autoSaveSlot;
    _$_12MutexTracker(&lock, 2);
    return slot;
}
