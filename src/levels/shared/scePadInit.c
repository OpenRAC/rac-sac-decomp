/* scePadInit -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the controller library in the given mode: binds its two servers on the
 * I/O processor, checks that the version of the module fits, and opens the
 * library. Between two attempts to bind a server it waits in an empty loop, as
 * the retail code does. Returns 0 when the version does not fit.
 *
 * Adapted from OpenRAC/rac3-decomp, PAL func_0013C268, through
 * OpenRAC/rac4-decomp, src/core/0013B1D0.c (GPL-3.0).
 */

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Loads the global pointer from memory and returns its old value; C cannot name the register. */
static __inline__ void *EeSwapInGp(void **p)
{
    void *old;

    __asm__ __volatile__("move %0,$28\n\tlw $28,%1" : "=&r"(old) : "m"(*p));
    return old;
}

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

typedef struct RpcClient {
    unsigned char unk0[0x24];
    int server;
} RpcClient;

extern int sceSifBindRpc(void *client, int number, int mode);
extern void scePrintf(const char *format, ...);
extern int func_FE_0CA400(void);
extern int func_FE_0C9090(int mode);
extern int D_FE_0010A848;
extern int D_FE_0010A84C;
extern void (*D_FE_0010A850)(void *);
extern void *D_FE_00252280;
extern RpcClient D_FE_00251FC0[];
extern char D_FE_0013E278[];
extern char D_FE_0013E2A0[];

int scePadInit(int mode)
{
    int i;
    int r;

    if (D_FE_0010A848 == 0) {
        while (1) {
            sceSifBindRpc(&D_FE_00251FC0[0], 0x80000100, 0);
            if (D_FE_00251FC0[0].server != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        while (1) {
            sceSifBindRpc(&D_FE_00251FC0[1], 0x80000101, 0);
            if (D_FE_00251FC0[1].server != 0) {
                break;
            }
            i = 0x10000;
            do {
                i--;
            } while (i != -1);
        }
        r = func_FE_0CA400();
        if ((r >> 8) != 4) {
            if (D_FE_0010A84C != 0) {
                scePrintf(D_FE_0013E278);
                scePrintf(D_FE_0013E2A0, 4, 0, r >> 8, r & 0xFF);
            }
            return 0;
        }
    }
    r = func_FE_0C9090(mode);
    D_FE_0010A848 = 1;
    return r;
}

typedef struct PadEvent {
    unsigned char unk0[0xC];
    void *argument;
} PadEvent;

/* Handler of the event for new controller data. */
static void func_FE_0C9048(PadEvent *event)
{
    void (*callback)(void *) = D_FE_0010A850;

    if (callback != 0) {
        void *savedGp = EeSwapInGp(&D_FE_00252280);

        callback(event->argument);
        EeSetGp(savedGp);
    }
    EeSync();
    EeEnableInterrupts();
}
