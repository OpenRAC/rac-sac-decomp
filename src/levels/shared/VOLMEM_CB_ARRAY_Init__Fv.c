/* VOLMEM_CB_ARRAY_Init__Fv -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the volume-memory callback array while holding the global mutex.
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
extern void CB_ARRAY_Init__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data);

void VOLMEM_CB_ARRAY_Init__Fv(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, g_pMcpGlobals->mutex);
    CB_ARRAY_Init__FP14tCB_ARRAY_DATA((tCB_ARRAY_DATA *)g_pMcpGlobals->cbArray);
    _$_12MutexTracker(&lock, 2);
}
