/* VOLMEM_CB_ARRAY_SetCB__FUiPFPv_v -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a callback in the volume-memory callback array while holding the global mutex.
 */

typedef struct MutexTracker {
    char pad_00[4];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

typedef struct McpGlobals {
    char pad_00[0x184];
    int mutex;                  /* 0x184 */
    char pad_188[0x25C - 0x188];
    char cbArray[1];            /* 0x25C */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

extern void __12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int CB_ARRAY_SetCB__FP14tCB_ARRAY_DATAUiPFPv_v(tCB_ARRAY_DATA *data, unsigned int index, void (*cb)(void *));

int VOLMEM_CB_ARRAY_SetCB__FUiPFPv_v(unsigned int index, void (*cb)(void *))
{
    MutexTracker lock;
    int result;

    __12MutexTrackeri(&lock, g_pMcpGlobals->mutex);
    result = CB_ARRAY_SetCB__FP14tCB_ARRAY_DATAUiPFPv_v((tCB_ARRAY_DATA *)g_pMcpGlobals->cbArray, index, cb);
    _$_12MutexTracker(&lock, 2);
    return result;
}
