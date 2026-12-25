/* BACKGSTREAMER_CLIENT_CancelLoad__F31eBACKGSTREAMER_CLIENT_LOCKTYPES -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the streamer to cancel the load in progress, for the client that holds it. Returns
 * whether there was one. The state is tested twice: it must be loading, then it must not be
 * canceling already, which the first test has ruled out.
 */

typedef struct MutexTracker {
    int mutex;                      /* 0x00 */
    unsigned char locked;           /* 0x04 */
} MutexTracker;

typedef struct tBACKGSTREAMER_CMD {
    int error;                      /* 0x00 */
    int state;                      /* 0x04 */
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
extern CommandRef D_L01_0027E018;
extern int D_L01_0027E01C;          /* client holding the streamer */

enum { STREAMER_LOADING = 1, STREAMER_CANCELING = 2 };

static __inline__ int IsLoading(const tBACKGSTREAMER_CMD *cmd)
{
    return cmd->state == STREAMER_LOADING;
}

int BACKGSTREAMER_CLIENT_CancelLoad__F31eBACKGSTREAMER_CLIENT_LOCKTYPES(int lockType)
{
    if (D_L01_0027E01C == 0)
        return 0;
    if (lockType != D_L01_0027E01C)
        return 0;
    {
        MutexTracker lock;

        __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
        if (IsLoading(D_L01_0027E018.cur) && D_L01_0027E018.cur->state != STREAMER_CANCELING) {
            D_L01_0027E018.cur->state = STREAMER_CANCELING;
            _$_12MutexTracker(&lock, 2);
            return 1;
        }
        _$_12MutexTracker(&lock, 2);
    }
    return 0;
}
