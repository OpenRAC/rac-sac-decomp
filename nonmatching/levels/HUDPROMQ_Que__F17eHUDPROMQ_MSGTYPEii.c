/* HUDPROMQ_Que__F17eHUDPROMQ_MSGTYPEii -- 564 bytes. FE.REL 0x03AE20 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10E; 22 of 141 words differ.
 * The pending entry's state is loaded into a different temporary than
 * retail uses, and the constant compares in the state-filter chain take
 * their temporaries the other way round, so some compare and branch
 * operands are swapped. The chain also differs in branch form, using a
 * branch-likely where retail uses a plain branch. The store of the new
 * state comes after the reload of the globals pointer instead of before it.
 * Mismatch class is register allocation, with some branch-form and
 * scheduling shifts.
 *
 * Posts a prompt message under the queue mutex: shows it directly if it
 * matches the active prompt, otherwise updates a pending entry of the same
 * type when the state transition is allowed, or enqueues a new message.
 *
 * Reopen with the entry state tested without the intermediate local, or
 * with the filter conditions written as a switch or in a different order,
 * to change which temporary holds the state.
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

typedef struct Game {
    char pad00[0x1C018];
    Queue queue;
} Game;

extern Game *g_pMcpGlobals;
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
    unsigned int cur;
    int result;
    Queue *q;

    __12MutexTrackeri(&lock, *(int *)((char *)g_pMcpGlobals + 0x1C084));
    memset(&m, 0, sizeof(m));
    m.type = type;
    m.state = state;
    m.arg = arg;
    if (type == D_FE_000FC820) {
        HUDPROMQ_Show__Fii(state, arg);
        _$_12MutexTracker(&lock, 2);
        return 1;
    }
    q = &g_pMcpGlobals->queue;
    if (q->head != q->tail) {
        for (i = 0; i < 8; i++) {
            if (Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals->queue, i) != 0
                && type == Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals->queue, i)->type) {
                cur = Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals->queue, i)->state;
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
                Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals->queue, i)->state = state;
                Peek__t5Queue2Z14tHUDPROMQ_NODEUi8Ui(&g_pMcpGlobals->queue, i)->arg = arg;
                _$_12MutexTracker(&lock, 2);
                return 1;
            }
        }
    }
    result = Que__t5Queue2Z14tHUDPROMQ_NODEUi8G14tHUDPROMQ_NODE(&g_pMcpGlobals->queue, &m);
    _$_12MutexTracker(&lock, 2);
    return result;
}
