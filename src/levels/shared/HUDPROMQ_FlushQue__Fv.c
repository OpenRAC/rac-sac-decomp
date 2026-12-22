/* HUDPROMQ_FlushQue__Fv -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the queue of the HUD prompts. Returns whether there was a prompt in it.
 */

typedef struct PromptQueue {
    char pad_00[0x60];
    int head;                       /* 0x60 */
    int tail;                       /* 0x64 */
} PromptQueue;

typedef struct McpGlobals {
    char pad_00000[0x1C018];
    PromptQueue prompts;            /* 0x1C018 */
    char pad_1C080[4];
    int promptMutex;                /* 0x1C084 */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *globals;            /* 0x00 */
} McpGlobalsRef;

typedef struct MutexTracker {
    int mutex;                      /* 0x00 */
    char pad_04[0xC];
} MutexTracker;

extern McpGlobalsRef g_pMcpGlobals;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);
extern void Reset__t5Queue2Z14tHUDPROMQ_NODEUi8(PromptQueue *self);

int HUDPROMQ_FlushQue__Fv(void)
{
    MutexTracker lock;
    PromptQueue *queue;

    __12MutexTrackeri(&lock, g_pMcpGlobals.globals->promptMutex);
    queue = &g_pMcpGlobals.globals->prompts;
    if (queue->head != queue->tail) {
        Reset__t5Queue2Z14tHUDPROMQ_NODEUi8(queue);
        _$_12MutexTracker(&lock, 2);
        return 1;
    }
    _$_12MutexTracker(&lock, 2);
    return 0;
}
