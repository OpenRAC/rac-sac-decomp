/* MEMCARDCLIENT_ClearLastASFailedDueToSleep__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls func_FE_066548 with the mask 0x40000 under the client mutex. In this game
 * that function ignores its arguments and returns 0; its result is dropped.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex;                  /* 0x000 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int func_FE_066548(int mask, void *param);

void MEMCARDCLIENT_ClearLastASFailedDueToSleep__Fv(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex);
    func_FE_066548(0x40000, 0);
    _$_12MutexTracker(&lock, 2);
}
