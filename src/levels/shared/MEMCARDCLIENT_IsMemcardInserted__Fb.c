/* MEMCARDCLIENT_IsMemcardInserted__Fb -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the memory card client's inserted flag bit is clear, while
 * holding the client's mutex. The argument is passed through to the mutex
 * tracker's constructor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MEMCARDCLIENT_SetSupressMemcardOperation__Fb.c.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex_id;        /* 0x00 */
    char pad_04[0xBC];
    int flags_C0;        /* 0xC0 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackerib(MutexTracker *self, int mutex, int flag);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARDCLIENT_IsMemcardInserted__Fb(int flag)
{
    MutexTracker lock;
    int result;

    __12MutexTrackerib(&lock, D_FE_00108AC8->mutex_id, flag);
    result = ((D_FE_00108AC8->flags_C0 >> 2) ^ 1) & 1;
    _$_12MutexTracker(&lock, 2);
    return result;
}
