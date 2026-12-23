/* SCRNPROMPTQ_Update__Fv -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the screen of the queued prompts: once the queue is empty and nothing is
 * shown any more, quits the game or goes back to what was there before.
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
extern unsigned char SCRNPROMPTQ_G_quitGameOnExit;

extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);
extern int HUDPROMQ_IsShowing__Fv(void);
extern void SCRNOPTIONS_QuitGame__Fv(void);
extern int PAUSEMODE_InStackMode__Fv(void);
extern int PAUSEMODE_PopLastPushedIfEqualTo__F18ePAUSEMODE_SCREENS(int screen);
extern void PAUSEMODE_PopPauseScreen__Fv(void);
extern int PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);

static __inline__ int IsEmpty(PromptQueue *queue)
{
    return queue->head == queue->tail;
}

void SCRNPROMPTQ_Update__Fv(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, g_pMcpGlobals.globals->promptMutex);
    if (IsEmpty(&g_pMcpGlobals.globals->prompts) && !HUDPROMQ_IsShowing__Fv()) {
        if (SCRNPROMPTQ_G_quitGameOnExit) {
            SCRNOPTIONS_QuitGame__Fv();
        } else if (PAUSEMODE_InStackMode__Fv()) {
            if (!PAUSEMODE_PopLastPushedIfEqualTo__F18ePAUSEMODE_SCREENS(1)) {
                PAUSEMODE_PopPauseScreen__Fv();
            }
        } else {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(PAUSEMODE_GetGameModeOnPauseModeEntrance__Fv(), 0);
        }
    }
    _$_12MutexTracker(&lock, 2);
}
