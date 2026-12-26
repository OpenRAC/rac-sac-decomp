/* HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a prompt message, or updates the state of the message of the same type that
 * is already pending. Shows it at once when that type is on display.
 */

typedef struct MutexTracker {
    char pad_00[0x10];
} MutexTracker;

typedef struct Msg {
    int type;
    int state;
    int arg;
} Msg;

typedef struct Queue {
    char pad00[0x60];
    unsigned int head;
    unsigned int tail;
} Queue;

typedef struct McpGlobals {
    char pad_00[0x1C018];
    Queue prompts;                  /* 0x1C018 */
    char pad_1C080[4];
    int promptMutex;                /* 0x1C084 */
} McpGlobals;

/* The holder of the one pointer to the globals. */
typedef struct McpGlobalsRef {
    McpGlobals *globals;            /* 0x00 */
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern int D_FE_000FC820;
extern void *memset(void *s, int c, unsigned int n);
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int flags);
extern void HUDPROMQ_Show__Fii(int state, int arg);
extern Msg *Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(Queue *q, unsigned int i);
extern int Que__t5Queue2Z14tHUDPROMQ_NODEUi8G14tHUDPROMQ_NODE(Queue *q, Msg *m);

int HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii(int type, int state, int arg)
{
    MutexTracker lock;
    Msg m;
    unsigned int i;
    int cur;
    int result;
    Queue *q;

    __12MutexTrackeri(&lock, g_pMcpGlobals.globals->promptMutex);
    memset(&m, 0, sizeof(m));
    m.type = type;
    m.state = state;
    m.arg = arg;
    if (type == D_FE_000FC820) {
        HUDPROMQ_Show__Fii(state, arg);
        _$_12MutexTracker(&lock, 2);
        return 1;
    }
    q = &g_pMcpGlobals.globals->prompts;
    if (q->head != q->tail) {
        for (i = 0; i < 8; i++) {
            if (Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals.globals->prompts, i) != 0
                && type == Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals.globals->prompts, i)->type) {
                cur = Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals.globals->prompts, i)->state;
                if (cur == 0xB2A || cur == 0xB2D) {
                    _$_12MutexTracker(&lock, 2);
                    return 0;
                }
                if ((cur == 0x641 || cur == 0xB31) && state != 0xB2A && state != 0xB2D) {
                    _$_12MutexTracker(&lock, 2);
                    return 0;
                }
                if ((cur == 0x643 || cur == 0xB33) && state != 0xB2A && state != 0x641 && state != 0xB2D && state != 0xB31) {
                    _$_12MutexTracker(&lock, 2);
                    return 0;
                }
                Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals.globals->prompts, i)->state = state;
                Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals.globals->prompts, i)->arg = arg;
                _$_12MutexTracker(&lock, 2);
                return 1;
            }
        }
    }
    result = Que__t5Queue2Z14tHUDPROMQ_NODEUi8G14tHUDPROMQ_NODE(&g_pMcpGlobals.globals->prompts, &m);
    _$_12MutexTracker(&lock, 2);
    return result;
}
