/* HUDPROMQ_Update__FUi -- 648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the prompt queue: shows the next queued prompt once the current one has run
 * out and the memory card allows it, refreshes the overlay while a prompt is up, and handles the
 * button that dismisses it.
 */

typedef struct PromptNode {
    int style;                              /* 0x00 */
    int text;                               /* 0x04 */
    int answer;                             /* 0x08 */
} PromptNode;

typedef struct PromptQueue {
    PromptNode items[8];                    /* 0x00 */
    int first;                              /* 0x60 */
    int count;                              /* 0x64 */
} PromptQueue;

typedef struct McpGlobals {
    char pad_00[0x1C018];
    PromptQueue prompts;                    /* 0x1C018 */
    char pad_1C080[4];
    int mutex;                              /* 0x1C084 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;
typedef struct MutexTracker { int mutex[4]; } MutexTracker;

typedef struct PromptStyle {
    unsigned int frame;                     /* 0x00 */
    unsigned int frameColor;                /* 0x04 */
    unsigned int icon;                      /* 0x08 */
    unsigned int answer;                    /* 0x0C */
    unsigned int pad_10[2];
} PromptStyle;

extern unsigned char HUDPROMQ_G_OkToShow;
extern unsigned char G_autosaveForce;
extern unsigned char G_NetworkSupressingMemcard;
extern McpGlobalsRef g_pMcpGlobals;
extern int D_L01_0026A534;
extern int D_L01_0026A54C;
extern int D_L01_0026A528;
extern int D_L01_0026A53C;
extern int D_L01_0026A554;
extern PromptStyle D_L01_0026A558[];
extern char D_L01_003AA680[];
extern void __12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int mode);
extern void HUDPROMQ_Terminate__Fb(int silent);
extern PromptNode *PeekLast__t5Queue2Z14tHUDPROMQ_NODEUi8(PromptQueue *queue);
extern int DeQueWithMemsetZero__t5Queue2Z14tHUDPROMQ_NODEUi8P14tHUDPROMQ_NODE(PromptQueue *queue, PromptNode *node);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_IsAutoSaveSlotSet__Fv(void);
extern void HUDPROMQ_Show__Fii(int text, int answer);
extern void HUDPROMQ_PauseModeKick__Fv(void);
extern void HUDDIAG_RefreshHide__FUi(unsigned int frames);
extern void FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb(void *overlay, unsigned int color, int in, int out, int frames, int additive);
extern int HUD_SetWidgetVisibility__FUib(unsigned int widget, int visible);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void PLAYER_RefreshActionButtonsDebounce__Fv(void);
extern void HUDPROMQ_ShowFor__FUi(unsigned int frames);
static __inline__ int IsEmpty(const PromptQueue *queue) { return queue->first == queue->count; }

void HUDPROMQ_Update__FUi(unsigned int buttons)
{
    if (!HUDPROMQ_G_OkToShow) {
        return;
    }
    D_L01_0026A54C = 0;
    if (D_L01_0026A534 == 0 && IsEmpty(&g_pMcpGlobals.instance->prompts)) {
        return;
    }
    if (D_L01_0026A534 == 0 || --D_L01_0026A534 == 0) {
        MutexTracker lock;

        if (IsEmpty(&g_pMcpGlobals.instance->prompts)) {
            HUDPROMQ_Terminate__Fb(0);
            return;
        }
        __12MutexTrackeri(&lock, g_pMcpGlobals.instance->mutex);
        if (!G_autosaveForce || PeekLast__t5Queue2Z14tHUDPROMQ_NODEUi8(&g_pMcpGlobals.instance->prompts)->text != 0xB04) {
            G_autosaveForce = 0;
        }
        if ((!G_NetworkSupressingMemcard && !MEMCARDCLIENT_MemcardIsBusy__Fb(0)) || G_autosaveForce) {
            PromptNode node;

            G_autosaveForce = 0;
            DeQueWithMemsetZero__t5Queue2Z14tHUDPROMQ_NODEUi8P14tHUDPROMQ_NODE(&g_pMcpGlobals.instance->prompts, &node);
            if ((node.text != 0xB3B && node.text != 0xB3E && node.text != 0xB08 && node.text != 0xB3F)
                || !MEMCARDCLIENT_IsAutoSaveSlotSet__Fv()) {
                D_L01_0026A528 = node.style;
                HUDPROMQ_Show__Fii(node.text, node.answer);
                HUDPROMQ_PauseModeKick__Fv();
            }
            _$_12MutexTracker(&lock, 2);
            return;
        }
        _$_12MutexTracker(&lock, 2);
    } else {
        HUDDIAG_RefreshHide__FUi(5);
        FADEOVERLAYOBJ_Refresh__FP12tFADEOVERLAYUiUcUcUcb(D_L01_003AA680, 0xB0000000, 0x20, 0x20, 2, 0);
    }
    if (D_L01_0026A53C) {
        D_L01_0026A53C--;
        return;
    }
    HUD_SetWidgetVisibility__FUib(D_L01_0026A558[D_L01_0026A554].icon, 1);
    if (D_L01_0026A528) {
        if (buttons & 0x80) {
            PLAYER_RefreshActionButtonsDebounce__Fv();
            D_L01_0026A54C = 1;
            HUDSOUND_Play__F9eHUDSOUND(1);
            D_L01_0026A534 = 1;
        } else {
            HUDPROMQ_ShowFor__FUi(5);
        }
    }
}
