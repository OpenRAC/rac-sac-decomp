/* VOLMEM_CB_ARRAY_DeInit__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the volatile-memory callback array while holding its mutex.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

extern char *g_pMcpGlobals;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern void CB_ARRAY_DeInit__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data);

void VOLMEM_CB_ARRAY_DeInit__Fv(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, *(int *)(g_pMcpGlobals + 0x184));
    CB_ARRAY_DeInit__FP14tCB_ARRAY_DATA((tCB_ARRAY_DATA *)(g_pMcpGlobals + 0x25C));
    _$_12MutexTracker(&lock, 2);
}
