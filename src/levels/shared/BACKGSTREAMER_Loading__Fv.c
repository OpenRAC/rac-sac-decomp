/* BACKGSTREAMER_Loading__Fv -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the requested part of a file for the current streamer command, working on a copy of
 * the command, and writes the result back.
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
extern char D_FE_00126788[];
extern int *HIT_fopen_internal__FPCcT0(char *name, char *mode);
extern int HIT_fseek__FPii9SEEKPARAM(int *file, int offset, int whence);
extern int HIT_fread__FPvUiUiPi(void *buffer, unsigned int size, unsigned int count, int *file);
extern int HIT_ferror__FPi(int *file);
extern int HIT_fclose__FPi(int *file);
extern void func_FE_067950(tBACKGSTREAMER_CMD *command);

void BACKGSTREAMER_Loading__Fv(void)
{
    tBACKGSTREAMER_CMD command;
    MutexTracker lock;
    int *file;
    int failed;

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    command = *D_FE_00108AD4.cur;
    _$_12MutexTracker(&lock, 2);

    command.error = 0;
    file = HIT_fopen_internal__FPCcT0(D_FE_00108AD4.cur->name, D_FE_00126788);
    if (file != 0) {
        HIT_fseek__FPii9SEEKPARAM(file, command.offset, 2);
        HIT_fread__FPvUiUiPi(command.buffer, 1, command.size, file);
        failed = HIT_ferror__FPi(file) != 0;
    } else {
        failed = 1;
    }
    if (HIT_fclose__FPi(file))
        failed = 1;
    if (failed)
        command.error = -1;
    else
        func_FE_067950(&command);

    __12MutexTrackeri(&lock, g_pMcpGlobals.p->streamerMutex);
    *D_FE_00108AD4.cur = command;
    _$_12MutexTracker(&lock, 2);
}
