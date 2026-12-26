/* sceMcGetEntSpace -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Memory card RPC wrapper: stores the port and slot, copies the name into
 * the shared request buffer and calls the card server for entry space.
 *
 * Adapted from rac5-sm-decomp src/boot/sceMcDelete.c.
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
    int unk10;
    char name[0x400];
} MemoryCardNameParam;

extern MemoryCardRpcClient D_FE_002522C0;
extern int D_FE_0010A904;
extern int D_FE_0010A900;
extern MemoryCardNameParam D_FE_00252370;
extern int D_FE_00253880[];
extern char func_FE_0D15C8[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);

int sceMcGetEntSpace(int port, int slot, char *name) {
    MemoryCardNameParam *request;
    int rpc_result;

    if (D_FE_002522C0.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(D_FE_0010A904) < 0) {
        return -0xC8;
    }
    if (name == 0 || name[0] == 0) {
        SignalSema(D_FE_0010A904);
        return -0xD2;
    }
    request = &D_FE_00252370;
    request->port = port;
    request->slot = slot;
    strncpy(request->name, name, 0x3FF);
    request->name[0x3FF] = 0;
    rpc_result = sceSifCallRpc(&D_FE_002522C0, 0x12, 1, request, 0x414, D_FE_00253880, 4,
                               (void *)func_FE_0D15C8, 0);
    if (rpc_result != 0) {
        SignalSema(D_FE_0010A904);
        return -0x5B;
    }
    D_FE_0010A900 = 0x12;
    return 0;
}
