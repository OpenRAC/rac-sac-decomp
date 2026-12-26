/* sceDevVif0GetCnd -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the state of the first vector interface into a structure. Returns 1, or 0 when the interface is
 * busy.
 */

typedef unsigned int u32;

typedef struct Vif0Cnd {
    u32 row[4];                     /* 0x00 */
    u32 col[4];                     /* 0x10 */
    u32 mask;                       /* 0x20 */
    u32 code;                       /* 0x24 */
    u32 stat;                       /* 0x28 */
    unsigned short itop;            /* 0x2C */
    unsigned short itops;           /* 0x2E */
    unsigned short mark;            /* 0x30 */
    unsigned short num;             /* 0x32 */
    unsigned char err;              /* 0x34 */
    unsigned char cl;               /* 0x35 */
    unsigned char wl;               /* 0x36 */
    unsigned char mode;             /* 0x37 */
} Vif0Cnd;

#define REG(address) (*(volatile u32 *)(address))

extern u32 func_FE_0C8CC8(void);

int sceDevVif0GetCnd(Vif0Cnd *cnd)
{
    u32 cycle = REG(0x10003840);

    if (func_FE_0C8CC8() >= 2) {
        return 0;
    }
    cnd->row[0] = REG(0x10003900);
    cnd->row[1] = REG(0x10003910);
    cnd->row[2] = REG(0x10003920);
    cnd->row[3] = REG(0x10003930);
    cnd->col[0] = REG(0x10003940);
    cnd->col[1] = REG(0x10003950);
    cnd->col[2] = REG(0x10003960);
    cnd->col[3] = REG(0x10003970);
    cnd->mask = REG(0x10003870);
    cnd->code = REG(0x10003880);
    cnd->stat = REG(0x10003800);
    cnd->itop = REG(0x100038D0);
    cnd->itops = REG(0x10003890);
    cnd->mark = REG(0x10003830);
    cnd->num = REG(0x10003860);
    cnd->err = REG(0x10003820);
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->mode = REG(0x10003850);
    return 1;
}
