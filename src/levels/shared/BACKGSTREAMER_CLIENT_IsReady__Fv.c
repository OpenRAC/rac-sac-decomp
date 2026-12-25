/* BACKGSTREAMER_CLIENT_IsReady__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the streamer is idle and can take a command.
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

int BACKGSTREAMER_CLIENT_IsReady__Fv(void)
{
    MutexTracker lock;
    int result;

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    result = D_L01_0027E018.cur->state == 0;
    _$_12MutexTracker(&lock, 2);
    return result;
}
