/* func_00100990 -- 132 bytes.
 *
 * A function of the boot executable at 0x00100990; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates the semaphore "Vblank" when there is none yet, installs func_00100918
 * as the vertical blank callback and sets bit 35 of the program flags. Leaves
 * the callback and the flag alone when the semaphore cannot be created.
 */

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attr;
    const char *name;
} SemaParam;

typedef struct {
    char pad_00[0x38];
    unsigned long long flags;   /* 0x38 */
} State;

extern State D_00206320;
extern int D_0019EF24;
extern const char D_001FAC28[];
extern int func_00190D60(SemaParam *param);
extern int func_00176AE0(int callback);
extern int func_00100918(int cause);

void func_00100990(void)
{
    SemaParam param;

    param.max_count = 1;
    param.init_count = 0;
    param.name = D_001FAC28;
    if (D_0019EF24 == -1) {
        D_0019EF24 = func_00190D60(&param);
        if (D_0019EF24 == -1)
            return;
    }
    func_00176AE0((int)func_00100918);
    D_00206320.flags |= 1LL << 35;
}
