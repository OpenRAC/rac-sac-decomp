/* func_00181348 -- 332 bytes.
 *
 * A function of the boot executable at 0x00181348; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that lists directory entries into a table of
 * the caller. Returns -100 when the library is not set up, -200 when another
 * request is running, and -210 for an empty path. Otherwise it fills the
 * request record and calls function 13 of the card service without waiting. A
 * failed call releases the semaphore and returns -91; a started one stores 13
 * as the pending request and returns 0. Entries of 64 bytes are written back
 * from the cache first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcGetDir.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int mode;
    int maxent;
    int table;
    char name[0x400];
} MemoryCardDirParam;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern MemoryCardDirParam D_0028AD70;
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_001941C0(void *, int);
extern char *func_00185360(char *, const char *, unsigned int);
extern void func_00180868(void);

int func_00181348(int port, int slot, char *path, int mode, int maxent, int table) {
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    if (path == 0 || path[0] == 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0xD2;
    }
    D_0028AD70.port = port;
    D_0028AD70.slot = slot;
    D_0028AD70.mode = mode;
    D_0028AD70.maxent = maxent;
    D_0028AD70.table = table;
    func_00185360(D_0028AD70.name, path, 0x3FF);
    D_0028AD70.name[0x3FF] = 0;
    if (maxent >= 0) {
        func_001941C0((void *)table, maxent << 6);
    }
    rpc_result = func_00194BF8(&D_0028ACC0, 0xD, 1, &D_0028AD70, 0x414, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 0xD;
    return 0;
}
