/* MEMCARDCLIENT_SetSupressMemcardOperation__Fb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the memcard client's suppress flag while holding its mutex.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PD_CB_ARRAY_CallCB__FUi.c.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClient {
    int mutex_id;        /* 0x00 */
    char pad_04[0x112];
    unsigned char suppress; /* 0x116 */
} MemcardClient;

extern MemcardClient *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

void MEMCARDCLIENT_SetSupressMemcardOperation__Fb(int suppress)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex_id);
    D_FE_00108AC8->suppress = suppress;
    _$_12MutexTracker(&lock, 2);
}
