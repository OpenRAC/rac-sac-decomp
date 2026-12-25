/* BACKGSTREAMER_CLIENT_ClearErrorState__F31eBACKGSTREAMER_CLIENT_LOCKTYPES -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the error of the streamer, for the client that holds it. The function that follows
 * it in the original file does nothing and always succeeds.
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

int BACKGSTREAMER_CLIENT_ClearErrorState__F31eBACKGSTREAMER_CLIENT_LOCKTYPES(int lockType)
{
    if (D_L01_0027E01C == 0)
        return 0;
    if (lockType != D_L01_0027E01C)
        return 0;
    {
        MutexTracker lock;

        __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
        D_L01_0027E018.cur->error = 0;
        _$_12MutexTracker(&lock, 2);
    }
    return 1;
}

int func_L01_1BA910(void)
{
    return 1;
}
