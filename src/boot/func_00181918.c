/* func_00181918 -- 460 bytes.
 *
 * A function of the boot executable at 0x00181918; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts the memory card request that changes the directory entry of a file.
 * Returns -100 when the library is not set up, -200 when another request is
 * running, and -210 for an empty name. Otherwise it copies the 64-byte entry,
 * fills the request record, of the flags only the low three bits, flushes the
 * data cache and calls function 14 of the card service without waiting. A failed
 * call releases the semaphore and returns -91; a started one stores 14 as the
 * pending request and returns 0.
 */

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    unsigned char bytes[64];
} CardEntry;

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
extern CardEntry D_0028AD00;
extern MemoryCardNameParam D_0028AD70;
extern int D_0028C280[];
extern int func_00190DB0(int);
extern int func_00190D80(int);
extern int func_00190FE0(int);
extern int func_00194BF8(void *, int, int, void *, int, void *, int, void *, void *);
extern char *func_00185360(char *, const char *, unsigned int);
extern void func_00180868(void);

int func_00181918(int port, int slot, char *name, CardEntry *entry, unsigned int flags)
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
    flags &= 7;
    D_0028AD70.port = port;
    D_0028AD70.slot = slot;
    D_0028AD70.flags = flags;
    D_0028AD00 = *entry;
    D_0028AD70.table = &D_0028AD00;
    func_00185360(D_0028AD70.name, name, 0x3FF);
    D_0028AD70.name[0x3FF] = 0;
    func_00190FE0(0);
    rpc_result = func_00194BF8(&D_0028ACC0, 0xE, 1, &D_0028AD70, 0x414, D_0028C280, 4,
                               (void *)func_00180868, 0);
    if (rpc_result != 0) {
        func_00190D80(D_001CD8E4[0]);
        return -0x5B;
    }
    D_001CD8E0 = 0xE;
    return 0;
}
