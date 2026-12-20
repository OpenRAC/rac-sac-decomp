/* VOLMEM_CB_ARRAY_CallCB__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls one volatile-memory callback by index while holding the callback
 * mutex, and returns the result of the array call.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

extern char *g_pMcpGlobals;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi(tCB_ARRAY_DATA *data, unsigned int index);

int VOLMEM_CB_ARRAY_CallCB__FUi(unsigned int index)
{
    MutexTracker lock;
    int result;

    __12MutexTrackeri(&lock, *(int *)(g_pMcpGlobals + 0x184));
    result = CB_ARRAY_CallCB__FP14tCB_ARRAY_DATAUi((tCB_ARRAY_DATA *)(g_pMcpGlobals + 0x25C), index);
    _$_12MutexTracker(&lock, 2);
    return result;
}
