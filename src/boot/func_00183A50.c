/* func_00183A50 -- 744 bytes.
 *
 * Starts or ends the disc library. Returns 0 at once while a command still
 * runs. Otherwise resets the state of the commands, connects to the server on
 * the I/O processor and sends it the mode, then checks the versions of two
 * modules. Mode 5 ends the callback system, every other mode creates the
 * semaphores and starts it. Returns 0 when the mode cannot be sent, 1 on
 * success and 2 for old modules. The retail code also waits with empty loops
 * between two tries. Other threads and the callbacks use the state words too,
 * so some of them are volatile.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/sceCdInit.c, and
 * OpenRAC/rac4-decomp, src/core/001376B0.c (GPL-3.0).
 */

typedef struct RpcClient {
    unsigned char reserved[0x24];
    int server;                 /* 0x24 */
} RpcClient;

extern RpcClient D_0028EE28;
extern int D_0028EE80;
extern int D_001CEC40[4];
extern int D_001CDA50;
extern volatile int D_001CDA60;
extern volatile int D_001CDA64;
extern volatile int D_001CDA68;
extern volatile int D_001CDA6C;
extern int D_001CDA84;
extern int D_001CDA88;
extern int D_001CDA8C;
extern int D_001CDA7C;
extern int D_001CDA94;
extern int D_001CDA90;
extern volatile int D_001CDA78;
extern int D_001CDA9C;
extern int D_001CDA98;
extern const char D_002046B0[];
extern const char D_002046D0[];

extern int func_00182F50(void);
extern int func_00183038(void);
extern int func_001831B0(void);
extern int func_001837D8(int wait);
extern int func_00193810(const char *format, ...);
extern void func_001941C0(void *address, int size);
extern void func_00194270(unsigned int mode);
extern int func_00194A18(RpcClient *client, unsigned int server, int mode);
extern int func_00194BF8(RpcClient *client, int command, int mode, void *send, int sendSize, void *receive,
                         int receiveSize, void *callback, void *argument);

int func_00183A50(int mode)
{
    int result;
    int spin;
    int status;
    int minimum;
    int first;
    int second;
    int *reply;

    if (func_001837D8(1) != 0) return 0;
    func_00194270(0);
    D_001CDA64 = 1;
    D_001CDA8C = -1;
    D_001CDA7C = -1;
    D_001CDA94 = -1;
    D_001CDA90 = -1;
    D_001CDA98 = -1;
    D_001CDA88 = -1;
    D_001CDA78 = 0;
    D_001CDA9C++;
    while (1) {
        result = func_00194A18(&D_0028EE28, 0x80000592, 0);
        if (result < 0) {
            if (D_001CDA50 > 0) func_00193810(D_002046B0, result, D_001CDA9C);
            spin = 0x100000;
            do {
                spin--;
            } while (spin != -1);
            continue;
        }
        if (D_0028EE28.server != 0) {
            D_001CDA98 = 0;
            D_0028EE80 = mode;
            reply = D_001CEC40;
            func_001941C0(&D_0028EE80, 4);
            if (func_00194BF8(&D_0028EE28, 0, 0, &D_0028EE80, 4, reply, 0x10, 0, 0) < 0) {
                D_001CDA64 = 0;
                return 0;
            }
            break;
        }
        spin = 0x100000;
        do {
            spin--;
        } while (spin != -1);
    }
    first = *(int *)((unsigned int)&reply[1] | 0x20000000);
    second = *(int *)((unsigned int)&reply[2] | 0x20000000);
    minimum = *(int *)((unsigned int)&reply[3] | 0x20000000);
    status = 1;
    if (minimum != 0xFF) {
        if (minimum == 0xFE)
            D_001CDA50 = 1;
        else if (first / 256 < 2 || second / 256 < 2)
            status = 2;
    }
    D_001CDA64 = 0;

    switch (mode) {
    case 5:
        if (D_001CDA50 > 0) func_00193810(D_002046D0);
        func_00183038();
        D_001CDA68 = -1;
        D_001CDA6C = -1;
        D_001CDA60 = -1;
        D_001CDA84 = 0;
        break;
    case 0:
    case 1:
    default:
        func_00182F50();
        func_001831B0();
        D_001CDA84 = 1;
        break;
    }
    return status;
}
