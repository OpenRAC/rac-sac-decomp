/* sceMcInit -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcInit.c (commit 3470a58cb).
 */



/* Set up both memory-card semaphores and check the server versions. */
struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern int D_FE_0010A904[], D_FE_0010A908[], D_FE_0010A90C[];
extern MemoryCardRpcClient D_FE_002522C0;
extern unsigned char D_FE_00252340[];
extern int D_FE_00253880[];
extern char D_FE_0013EDC8[], D_FE_0013EDD8[], D_FE_0013EDF0[], D_FE_0013EE08[];
extern char D_FE_0013EE28[], D_FE_0013EE50[];

extern int CreateSema(struct SemaParam *p);
extern int DeleteSema(int sema);
extern int WaitSema(int sema);
extern int SignalSema(int sema);
extern int DelayThread(int usec);
extern int sceMcSync(int mode, int *command, int *result);
extern void sceSifInitRpc(unsigned int mode);
extern int sceSifBindRpc(void *client, unsigned int service, int mode);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void scePrintf(const char *format, ...);
extern int func_FE_0D2BE8(void);

int sceMcInit(void)
{
    struct SemaParam parameters;
    int attempts = 0;

    if (D_FE_0010A904[0] < 0) {
        parameters.init_count = 1;
        parameters.option = (unsigned)D_FE_0013EDC8;
        parameters.max_count = 1;
        D_FE_0010A904[0] = CreateSema(&parameters);
        if (D_FE_0010A904[0] == -1) {
            return -101;
        }
        parameters.max_count = 1;
        parameters.init_count = 0;
        parameters.option = (unsigned)D_FE_0013EDD8;
        D_FE_0010A908[0] = CreateSema(&parameters);
        if (D_FE_0010A908[0] == -1) {
            DeleteSema(D_FE_0010A904[0]);
            D_FE_0010A904[0] = -1;
            return -101;
        }
    }

    sceMcSync(0, 0, 0);
    WaitSema(D_FE_0010A904[0]);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&D_FE_002522C0, 0x80000400U, 0) < 0) {
            scePrintf(D_FE_0013EDF0);
            for (;;) {
            }
        }
        if (D_FE_002522C0.is_initialized) {
            break;
        }
        DelayThread(10000);
        if (++attempts >= 512) {
            /* Retail keeps the created semaphores on this timeout. */
            scePrintf(D_FE_0013EE08);
            return -91;
        }
    }

    D_FE_0010A90C[0] = func_FE_0D2BE8();
    if (D_FE_0010A90C[0] < 0) {
        DeleteSema(D_FE_0010A904[0]);
        D_FE_0010A904[0] = -1;
        DeleteSema(D_FE_0010A908[0]);
        D_FE_0010A908[0] = -1;
        return -101;
    }

    if (sceSifCallRpc(&D_FE_002522C0, 0xFE, 0, D_FE_00252340, 0x30,
                      D_FE_00253880, 0xC, 0, 0) < 0) {
        D_FE_002522C0.is_initialized = 0;
        DeleteSema(D_FE_0010A904[0]);
        D_FE_0010A904[0] = -1;
        DeleteSema(D_FE_0010A908[0]);
        D_FE_0010A908[0] = -1;
        return -91;
    }

    if (D_FE_00253880[1] < 0x20A) {
        scePrintf(D_FE_0013EE28);
        D_FE_002522C0.is_initialized = 0;
        DeleteSema(D_FE_0010A904[0]);
        D_FE_0010A904[0] = -1;
        DeleteSema(D_FE_0010A908[0]);
        D_FE_0010A908[0] = -1;
        return -120;
    }
    if (D_FE_00253880[2] < 0x20E) {
        scePrintf(D_FE_0013EE50);
        D_FE_002522C0.is_initialized = 0;
        DeleteSema(D_FE_0010A904[0]);
        D_FE_0010A904[0] = -1;
        DeleteSema(D_FE_0010A908[0]);
        D_FE_0010A908[0] = -1;
        return -121;
    }

    SignalSema(D_FE_0010A904[0]);
    return D_FE_00253880[0];
}
