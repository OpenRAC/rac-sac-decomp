/* func_00183848 -- 344 bytes.
 *
 * Prepares a synchronous disc command: takes the command semaphore, records
 * the command number, and binds the command server on the I/O processor the
 * first time. Returns 1 when the command can be sent, 0 when the semaphore or
 * the library is busy. The retail code also spins in two empty countdown
 * loops, one after a failed bind and one while the server is not there yet.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/_sceCd_scmd_prechk.c.
 */

typedef struct RpcClient {
    char pad_00[0x24];
    int server;                         /* 0x24 */
} RpcClient;

extern volatile int D_001CDA6C;         /* command semaphore */
extern int D_001CDA50;                  /* level of the messages */
extern int D_001CDA58;                  /* current command */
extern int D_001CDA94;                  /* negative until the server is bound */
extern RpcClient D_001CF5C0;
extern const char D_00204670[];         /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */
extern const char D_00204698[];         /* "Libcdvd bind err S cmd\n" */

extern void func_00182F50(void);
extern int func_001837D8(int mode);
extern int func_00190D80(int semaphore);
extern int func_00190DB0(int semaphore);
extern int func_00193810(const char *format, ...);
extern void func_00194270(int mode);
extern int func_00194A18(RpcClient *client, unsigned int server, int mode);

int func_00183848(int command)
{
    int spin;

    func_00182F50();
    if (D_001CDA6C != func_00190DB0(D_001CDA6C)) {
        if (D_001CDA50 > 0) {
            func_00193810(D_00204670, command, D_001CDA58);
        }
        return 0;
    }
    D_001CDA58 = command;
    if (func_001837D8(1) != 0) {
        func_00190D80(D_001CDA6C);
        return 0;
    }
    func_00194270(0);
    if (D_001CDA94 >= 0) {
        return 1;
    }
    for (;;) {
        if (func_00194A18(&D_001CF5C0, 0x80000593, 0) < 0) {
            if (D_001CDA50 > 0) {
                func_00193810(D_00204698);
            }
            for (spin = 0x100000; spin != -1; spin--) {
            }
            continue;
        }
        if (D_001CF5C0.server != 0) {
            break;
        }
        for (spin = 0x100000; spin != -1; spin--) {
        }
    }
    D_001CDA94 = 0;
    return 1;
}
