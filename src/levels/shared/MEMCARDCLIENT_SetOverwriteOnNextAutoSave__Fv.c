/* MEMCARDCLIENT_SetOverwriteOnNextAutoSave__Fv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the memcard client's overwrite-on-next-autosave byte while holding
 * its mutex. Returns 1 when the client exists, 0 otherwise.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MEMCARDCLIENT_SetSupressMemcardOperation__Fb.c.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct MemcardClientState {
    int mutex_id;                 /* 0x00 */
    char pad_04[0x118];
    unsigned char overwrite;      /* 0x11C */
} MemcardClientState;

extern MemcardClientState *D_FE_00108AC8;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);

int MEMCARDCLIENT_SetOverwriteOnNextAutoSave__Fv(void)
{
    MutexTracker lock;

    if (!D_FE_00108AC8) {
        return 0;
    }
    __12MutexTrackeri(&lock, D_FE_00108AC8->mutex_id);
    D_FE_00108AC8->overwrite = 1;
    _$_12MutexTracker(&lock, 2);
    return 1;
}
