/* PD_CB_ARRAY_SetUserData__FUiPv -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the user data of a callback-array slot while holding the global mutex.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VOLMEM_CB_ARRAY_SetCB__FUiPFPv_v.c.
 */

typedef struct MutexTracker {
    char pad_00[4];
} MutexTracker;

typedef struct tCB_ARRAY_DATA tCB_ARRAY_DATA;

typedef struct McpGlobals {
    char pad_00[0x178];
    int mutex;                  /* 0x178 */
    char pad_17C[0x1D8 - 0x17C];
    char cbArray[1];            /* 0x1D8 */
} McpGlobals;

extern McpGlobals *g_pMcpGlobals;

extern void __12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern int CB_ARRAY_SetUserData__FP14tCB_ARRAY_DATAUiPv(tCB_ARRAY_DATA *data, unsigned int index, void *userData);

int PD_CB_ARRAY_SetUserData__FUiPv(unsigned int index, void *userData)
{
    MutexTracker lock;
    int result;

    __12MutexTrackeri(&lock, g_pMcpGlobals->mutex);
    result = CB_ARRAY_SetUserData__FP14tCB_ARRAY_DATAUiPv((tCB_ARRAY_DATA *)g_pMcpGlobals->cbArray, index, userData);
    _$_12MutexTracker(&lock, 2);
    return result;
}
