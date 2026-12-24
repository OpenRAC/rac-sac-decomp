/* func_00181AE8 -- 344 bytes.
 *
 * A function of the boot executable at 0x00181AE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that gives a file a new name. Returns -100
 * when the library is not set up, -200 when another request is running, and
 * -210 for an empty old name or a missing new one. Otherwise it fills the
 * request record and calls function 14 of the card service without waiting. A
 * failed call releases the semaphore and returns -91; a started one stores 19
 * as the pending request and returns 0. The new name is copied to a buffer of
 * its own, and the request record points to its entry.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcRename.c.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int flags;
    int unk0C;
    void *unk10;
    char name[0x400];
} MemoryCardRenameParam;

typedef struct {
    unsigned char reserved_00[0x20];
    char name[0x20];
} MemoryCardRenameEntry;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern MemoryCardRenameParam D_0028AD70;
extern MemoryCardRenameEntry D_0028AD00;
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern char *func_00185360(char *, const char *, unsigned int);
extern int func_00190FE0(int);
extern void func_00180868(void);

int func_00181AE8(int port, int slot, char *name1, char *name2) {
    MemoryCardRenameParam *request;
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    if (name1 == 0 || name1[0] == 0 || name2 == 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0xD2;
    }
    request = &D_0028AD70;
    request->port = port;
    request->slot = slot;
    request->flags = 0x10;
    func_00185360(request->name, name1, 0x3FF);
    request->name[0x3FF] = 0;
    func_00185360(D_0028AD00.name, name2, 0x20);
    request->unk10 = &D_0028AD00;
    func_00190FE0(0);
    rpc_result = func_00194BF8(&D_0028ACC0, 0xE, 1, request, 0x414, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 0x13;
    return 0;
}
