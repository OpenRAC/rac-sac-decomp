/* MEMCARDCLIENT_HasQueuedError__Fb -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the memory card client has an error waiting to be shown, with its data
 * locked if asked.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemCardClient {
    int mutex;                      /* 0x00 */
    char pad_04[0xC4];
    unsigned char hasQueuedError;   /* 0xC8 */
} MemCardClient;

extern MemCardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);

unsigned char MEMCARDCLIENT_HasQueuedError__Fb(int lock)
{
    MutexTracker tracker;
    long long queued;

    if (lock) {
        __12MutexTrackeri(&tracker, D_FE_00108AC8->mutex);
        queued = D_FE_00108AC8->hasQueuedError;
        _$_12MutexTracker(&tracker, 2);
        return queued;
    }
    return D_FE_00108AC8->hasQueuedError;
}
