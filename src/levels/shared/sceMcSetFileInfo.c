/* sceMcSetFileInfo -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the memory card server to change the date, size or attribute fields of a
 * file; the request completes asynchronously.
 *
 * Adapted from rac-sac-decomp src/levels/shared/sceMcGetDir.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;             /* 0x24 */
} MemoryCardRpcClient;

/* Directory entry as the server exchanges it. */
typedef struct {
    char unk_00[0x40];
} MemoryCardFileInfo;

typedef struct {
    int port;                       /* 0x00 */
    int slot;                       /* 0x04 */
    int valid;                      /* 0x08 */
    int unk0C;                      /* 0x0C */
    MemoryCardFileInfo *info;       /* 0x10 */
    char name[0x400];               /* 0x14 */
} MemoryCardInfoParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904[];
extern int D_FE_0010A900;
extern MemoryCardFileInfo D_FE_00252300;
extern MemoryCardInfoParam D_FE_00252370;
extern int D_FE_00253880[];
extern int PollSema(int);
extern int SignalSema(int);
extern int FlushCache(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_FE_0D15C8(void);

int sceMcSetFileInfo(int port, int slot, const char *name, const MemoryCardFileInfo *info,
                     unsigned int valid)
{
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904[0]) < 0) {
        return -0xC8;
    }
    if (name == 0 || name[0] == 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0xD2;
    }
    valid &= 7;
    D_FE_00252370.port = port;
    D_FE_00252370.slot = slot;
    D_FE_00252370.valid = valid;
    D_FE_00252300 = *info;
    D_FE_00252370.info = &D_FE_00252300;
    strncpy(D_FE_00252370.name, name, 0x3FF);
    D_FE_00252370.name[0x3FF] = 0;
    FlushCache(0);
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0xE, 1, &D_FE_00252370, 0x414, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904[0]);
        return -0x5B;
    }
    D_FE_0010A900 = 0xE;
    return 0;
}
