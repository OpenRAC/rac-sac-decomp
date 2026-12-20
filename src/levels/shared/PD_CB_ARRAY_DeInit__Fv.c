/* PD_CB_ARRAY_DeInit__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the pad callback array while holding the global mutex.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VOLMEM_CB_ARRAY_Init__Fv.c.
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
extern void CB_ARRAY_DeInit__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data);

void PD_CB_ARRAY_DeInit__Fv(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, g_pMcpGlobals->mutex);
    CB_ARRAY_DeInit__FP14tCB_ARRAY_DATA((tCB_ARRAY_DATA *)g_pMcpGlobals->cbArray);
    _$_12MutexTracker(&lock, 2);
}
