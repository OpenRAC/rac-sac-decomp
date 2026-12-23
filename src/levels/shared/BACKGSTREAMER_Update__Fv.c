/* BACKGSTREAMER_Update__Fv -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs one step of the background streamer: starts a queued request, loads it, or finishes
 * the command, with the command locked.
 */

typedef struct MutexTracker {
    int mutex;                      /* 0x00 */
} __attribute__((aligned(16))) MutexTracker;

typedef struct tBACKGSTREAMER_CMD {
    int error;                      /* 0x00 */
    int state;                      /* 0x04 */
    unsigned char *buffer;          /* 0x08 */
    char *name;                     /* 0x0C */
    unsigned int offset;            /* 0x10 */
    unsigned int size;              /* 0x14 */
} tBACKGSTREAMER_CMD;

typedef struct McpGlobals {
    char pad_00[0x1C08C];
    int streamerMutex;              /* 0x1C08C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *p;
} McpGlobalsRef;

typedef struct CommandRef {
    tBACKGSTREAMER_CMD *cur;
} CommandRef;

extern McpGlobalsRef g_pMcpGlobals;
extern MutexTracker *__12MutexTrackeri(MutexTracker *self, int mutex);
extern void _$_12MutexTracker(MutexTracker *self, int inCharge);
extern CommandRef D_FE_00108AD4;
extern void func_FE_067950(tBACKGSTREAMER_CMD *command);
extern void BACKGSTREAMER_Loading__Fv(void);

static __inline__ unsigned int GetState(void)
{
    MutexTracker lock;
    unsigned int state;

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    state = D_FE_00108AD4.cur->state;
    _$_12MutexTracker(&lock, 2);
    return state;
}

static __inline__ void FinishCommand(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    func_FE_067950(D_FE_00108AD4.cur);
    _$_12MutexTracker(&lock, 2);
}

static __inline__ void StartCommand(void)
{
    MutexTracker lock;

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    if (D_FE_00108AD4.cur->name != 0)
        D_FE_00108AD4.cur->state = 1;
    _$_12MutexTracker(&lock, 2);
}

void BACKGSTREAMER_Update__Fv(void)
{
    switch (GetState()) {
    case 2:
        FinishCommand();
        break;
    case 1:
        BACKGSTREAMER_Loading__Fv();
        break;
    case 0:
    default:
        StartCommand();
        break;
    }
}
