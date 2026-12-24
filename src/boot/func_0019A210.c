/* func_0019A210 -- 340 bytes.
 *
 * A function of the boot executable at 0x0019A210; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends the reset command with an argument string and a mode to the I/O
 * processor. Copies the string into the command packet, starts its transfer
 * and updates the status registers shared with the I/O processor. Returns 1
 * when the transfer was started and 0 otherwise.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSifResetIop.c.
 */

typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;

typedef struct {
    u64 psize : 8;
    u64 dsize : 24;
    u64 dest : 32;
    s32 cid;
    u32 opt;
} SifCmdHeader;

typedef struct {
    SifCmdHeader header;
    s32 arglen;
    s32 mode;
    char arg[80];
} SifResetPacket;

typedef struct {
    u32 data;
    u32 addr;
    s32 size;
    s32 mode;
} SifDmaData;

extern SifResetPacket D_00293440;
extern void func_00191030(void);
extern u32 func_00191170(s32 reg);
extern u32 func_00191160(u32 reg, u32 val);
extern void func_001941C0(void *p, s32 size);
extern u32 func_00191120(SifDmaData *dma, s32 count);
extern void func_0019C6D8(int no, int mode);

int func_0019A210(const char *arg, s32 mode) {
    SifDmaData dma;
    u32 addr;
    s32 arglen;

    func_0019C6D8(0, 0);
    func_0019C6D8(1, 0);
    func_00191030();
    addr = func_00191170(0x80000000);
    D_00293440.mode = mode;
    for (arglen = 0; arg[arglen] != 0; arglen++) {
        D_00293440.arg[arglen] = arg[arglen];
    }
    D_00293440.header.dest = 0;
    D_00293440.arglen = arglen;
    D_00293440.header.cid = 0x80000003;
    D_00293440.header.dsize = 0;
    D_00293440.header.psize = sizeof(SifResetPacket);
    dma.data = (u32)&D_00293440;
    dma.addr = addr;
    dma.size = sizeof(SifResetPacket);
    dma.mode = 0x44;
    func_001941C0(&D_00293440, sizeof(SifResetPacket));
    func_00191160(4, 0x40000);
    if (func_00191120(&dma, 1)) {
        func_00191160(4, 0x10000);
        func_00191160(4, 0x20000);
        func_00191160(0x80000002, 0);
        func_00191160(0x80000000, 0);
        return 1;
    }
    return 0;
}
