/* sceCdInit -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the disc library in the given mode: binds the server on the I/O
 * processor, sends it the mode, reads the versions of the reply, and creates the
 * semaphores and the power handler. Mode 5 takes them down again. Returns 0 when
 * the server is busy or the call fails, 2 when one of the versions is older than
 * 2, else 1.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/001376B0.c (GPL-3.0).
 */

typedef struct {
    unsigned char pad[0x24];
    int server;
} CdInitRpcClient;

extern int SCE_CD_debug;

/* The volatile ones are changed by the handlers of disc events. */
extern volatile int D_FE_0010AA60;

extern volatile int D_FE_0010AA64;
extern volatile int _sceCd_ncmd_semid;
extern volatile int _sceCd_scmd_semid;
extern volatile int _sceCd_ee_read_mode;
extern int D_FE_0010AA7C;
extern int _sceCd_CdInit_ON;
extern int D_FE_0010AA88;
extern int D_FE_0010AA8C;
extern int D_FE_0010AA90;
extern int D_FE_0010AA94;
extern int D_FE_0010AA98;
extern int D_FE_0010AA9C;
extern int _sceCd_scmdrdata[];
extern CdInitRpcClient D_FE_00256428;
extern int D_FE_00256480[];
extern char D_FE_0013F048[];
extern char D_FE_0013F068[];
extern int sceCdSyncS(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(void *, int, int);
extern void scePrintf(const char *, ...);
extern void sceSifWriteBackDCache(void *, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_FE_0D36A0(void);
extern void func_FE_0D35B8(void);
extern int func_FE_0D3818(void);

int sceCdInit(int mode) {
    int status;
    int result;
    int delay;
    int serverStatus;
    int versionA;
    int versionB;
    int *reply;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    D_FE_0010AA64 = 1;
    D_FE_0010AA8C = -1;
    D_FE_0010AA7C = -1;
    D_FE_0010AA94 = -1;
    D_FE_0010AA90 = -1;
    D_FE_0010AA98 = -1;
    D_FE_0010AA88 = -1;
    _sceCd_ee_read_mode = 0;
    D_FE_0010AA9C++;
    while (1) {
        status = sceSifBindRpc(&D_FE_00256428, 0x80000592, 0);
        if (status < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf(D_FE_0013F048, status, D_FE_0010AA9C);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (D_FE_00256428.server != 0) {
            D_FE_0010AA98 = 0;
            D_FE_00256480[0] = mode;
            sceSifWriteBackDCache(D_FE_00256480, 4);
            reply = _sceCd_scmdrdata;
            if (sceSifCallRpc(&D_FE_00256428, 0, 0, D_FE_00256480, 4, reply, 0x10, 0, 0) < 0) {
                D_FE_0010AA64 = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    versionA = *(int *)((unsigned int)&reply[1] | 0x20000000);
    versionB = *(int *)((unsigned int)&reply[2] | 0x20000000);
    serverStatus = *(int *)((unsigned int)&reply[3] | 0x20000000);
    result = 1;
    /* 0xFE enables diagnostics. Other ordinary replies carry two version words. */
    if (serverStatus != 0xFF) {
        if (serverStatus == 0xFE) {
            SCE_CD_debug = 1;
        } else if (versionA / 256 < 2 || versionB / 256 < 2) {
            result = 2;
        }
    }
    D_FE_0010AA64 = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            scePrintf(D_FE_0013F068);
        }
        func_FE_0D36A0();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        D_FE_0010AA60 = -1;
        _sceCd_CdInit_ON = 0;
        break;
    case 0:
    case 1:
    default:
        func_FE_0D35B8();
        func_FE_0D3818();
        _sceCd_CdInit_ON = 1;
        break;
    }
    return result;
}
