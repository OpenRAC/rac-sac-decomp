/* func_00181528 -- 320 bytes.
 *
 * A function of the boot executable at 0x00181528; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that changes the current directory. Returns -100
 * when the library is not set up, -200 when another request is running, and -210
 * for an empty name. Otherwise it fills the request record and calls function 12
 * of the card service without waiting. A failed call releases the semaphore and
 * returns -91; a started one stores 12 as the pending request and returns 0. The
 * callback at the end of the request copies the name of the previous directory
 * to the given buffer.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int flags;
    int maxent;
    void *table;
    char name[0x400];
} MemoryCardNameParam;

extern MemoryCardRpcClient D_0028ACC0;
extern int D_001CD8E4[];
extern int D_001CD8E0;
extern MemoryCardNameParam D_0028AD70;
extern char D_0028B280[0x400];
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_001941C0(void *, int);
extern char *func_00185360(char *, const char *, unsigned int);
extern void func_00181498(char *name);

int func_00181528(int port, int slot, char *name, char *previous)
{
    int rpc_result;

    if (D_0028ACC0.is_initialized == 0) {
        return -0x64;
    }
    if (func_00190DB0(D_001CD8E4[0]) < 0) {
        return -0xC8;
    }
    if (name == 0 || name[0] == 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0xD2;
    }
    D_0028AD70.port = port;
    D_0028AD70.slot = slot;
    D_0028AD70.table = D_0028B280;
    func_00185360(D_0028AD70.name, name, 0x3FF);
    D_0028AD70.name[0x3FF] = 0;
    func_001941C0(D_0028B280, 0x400);
    rpc_result = func_00194BF8(&D_0028ACC0, 0xC, 1, &D_0028AD70, 0x414, D_0028C280, 4,
                               (void *)func_00181498, previous);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 0xC;
    return 0;
}
