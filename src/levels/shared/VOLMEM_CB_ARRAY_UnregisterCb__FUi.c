/* VOLMEM_CB_ARRAY_UnregisterCb__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unregisters a volume-memory callback from the shared callback array while holding the volume-memory mutex.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

extern char *g_pMcpGlobals;
extern void __12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int in_charge);
extern int CB_ARRAY_Unregister__FP14tCB_ARRAY_DATAUi(tCB_ARRAY_DATA *array, unsigned int id);

int VOLMEM_CB_ARRAY_UnregisterCb__FUi(unsigned int id)
{
    MutexTracker tracker;
    int result;

    __12MutexTrackeri(&tracker, *(int *)(g_pMcpGlobals + 0x184));
    result = CB_ARRAY_Unregister__FP14tCB_ARRAY_DATAUi((tCB_ARRAY_DATA *)(g_pMcpGlobals + 0x25C), id);
    _$_12MutexTracker(&tracker, 2);
    return result;
}
