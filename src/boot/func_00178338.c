/* func_00178338 -- 384 bytes.
 *
 * A function of the boot executable at 0x00178338; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the registers of the first vector interface to a structure. Returns 1,
 * or 0 without a copy when the interface is neither idle nor stopped. The cycle
 * register is read before that test.
 */

#define VIF0_STAT (*(volatile unsigned int *)0x10003800)
#define VIF0_ERR (*(volatile unsigned int *)0x10003820)
#define VIF0_MARK (*(volatile unsigned int *)0x10003830)
#define VIF0_CYCLE (*(volatile unsigned int *)0x10003840)
#define VIF0_MODE (*(volatile unsigned int *)0x10003850)
#define VIF0_NUM (*(volatile unsigned int *)0x10003860)
#define VIF0_MASK (*(volatile unsigned int *)0x10003870)
#define VIF0_CODE (*(volatile unsigned int *)0x10003880)
#define VIF0_ITOPS (*(volatile unsigned int *)0x10003890)
#define VIF0_ITOP (*(volatile unsigned int *)0x100038D0)
#define VIF0_R0 (*(volatile unsigned int *)0x10003900)
#define VIF0_R1 (*(volatile unsigned int *)0x10003910)
#define VIF0_R2 (*(volatile unsigned int *)0x10003920)
#define VIF0_R3 (*(volatile unsigned int *)0x10003930)
#define VIF0_C0 (*(volatile unsigned int *)0x10003940)
#define VIF0_C1 (*(volatile unsigned int *)0x10003950)
#define VIF0_C2 (*(volatile unsigned int *)0x10003960)
#define VIF0_C3 (*(volatile unsigned int *)0x10003970)

typedef struct {
    unsigned int row[4];      /* 0x00 */
    unsigned int column[4];   /* 0x10 */
    unsigned int mask;        /* 0x20 */
    unsigned int code;        /* 0x24 */
    unsigned int status;      /* 0x28 */
    unsigned short itop;      /* 0x2C */
    unsigned short itops;     /* 0x2E */
    unsigned short mark;      /* 0x30 */
    unsigned short num;       /* 0x32 */
    unsigned char error;      /* 0x34 */
    unsigned char cycle;      /* 0x35 */
    unsigned char writeCycle; /* 0x36 */
    unsigned char mode;       /* 0x37 */
} Vif0State;

extern int func_001782E8(void);

int func_00178338(Vif0State *state)
{
    unsigned int cycle = VIF0_CYCLE;
    int status = func_001782E8();

    if (status != 0 && status != 1)
        return 0;
    state->row[0] = VIF0_R0;
    state->row[1] = VIF0_R1;
    state->row[2] = VIF0_R2;
    state->row[3] = VIF0_R3;
    state->column[0] = VIF0_C0;
    state->column[1] = VIF0_C1;
    state->column[2] = VIF0_C2;
    state->column[3] = VIF0_C3;
    state->mask = VIF0_MASK;
    state->code = VIF0_CODE;
    state->status = VIF0_STAT;
    state->itop = VIF0_ITOP;
    state->itops = VIF0_ITOPS;
    state->mark = VIF0_MARK;
    state->num = VIF0_NUM;
    state->error = VIF0_ERR;
    state->cycle = cycle;
    state->writeCycle = cycle >> 8;
    state->mode = VIF0_MODE;
    return 1;
}
