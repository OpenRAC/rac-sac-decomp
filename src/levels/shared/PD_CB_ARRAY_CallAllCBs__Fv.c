/* PD_CB_ARRAY_CallAllCBs__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls every registered pad callback while holding the callback mutex,
 * and returns the result of the array call.
 */

/* Adapted from rac-sac-decomp src/levels/shared/VOLMEM_CB_ARRAY_CallAllCBs__Fv.c. */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

extern char *g_pMcpGlobals;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int CB_ARRAY_CallAllCBs__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data);

int PD_CB_ARRAY_CallAllCBs__Fv(void)
{
    MutexTracker lock;
    int result;

    __12MutexTrackeri(&lock, *(int *)(g_pMcpGlobals + 0x178));
    result = CB_ARRAY_CallAllCBs__FP14tCB_ARRAY_DATA((tCB_ARRAY_DATA *)(g_pMcpGlobals + 0x1D8));
    _$_12MutexTracker(&lock, 2);
    return result;
}
