/* BACKGSTREAMER_CLIENT_RequestLoad__F31eBACKGSTREAMER_CLIENT_LOCKTYPESPcPUcUiUi -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the load of a part of a file for the client that holds the streamer. Fails when an
 * argument is missing or the streamer is busy.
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
extern CommandRef D_L01_0027E018;
extern int D_L01_0027E01C;          /* client holding the streamer */

int BACKGSTREAMER_CLIENT_RequestLoad__F31eBACKGSTREAMER_CLIENT_LOCKTYPESPcPUcUiUi(
    int lockType, char *name, unsigned char *buffer, unsigned int size, unsigned int offset)
{
    if (D_L01_0027E01C == 0)
        return 0;
    if (lockType != D_L01_0027E01C)
        return 0;
    if (name == 0 || buffer == 0 || size == 0)
        return 0;
    {
        MutexTracker lock;

        __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
        if (D_L01_0027E018.cur->error == 0 && D_L01_0027E018.cur->state == 0) {
            D_L01_0027E018.cur->name = name;
            D_L01_0027E018.cur->buffer = buffer;
            D_L01_0027E018.cur->size = size;
            D_L01_0027E018.cur->offset = offset;
            _$_12MutexTracker(&lock, 2);
            return 1;
        }
        _$_12MutexTracker(&lock, 2);
    }
    return 0;
}
