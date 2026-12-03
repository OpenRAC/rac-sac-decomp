/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012D488.c.
 * Preserve the upstream notices accompanying the C source. */

typedef unsigned char u8;
typedef int s32;

/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124988 (NTSC-U func_00124988, commit 403f30a9) */
struct SemaphoreParams {
    int reserved_00;
    int max_count;
    int initial_count;
    int reserved_0c;
    int reserved_10;
    void *address;
    int reserved[2];
};

extern int D_001D01E0;
extern int D_001D01E4;
extern char D_00205B30[];
extern char D_00205B40[];
extern int func_00190D60(struct SemaphoreParams *parameters);

void func_0019A558(void) {
    struct SemaphoreParams settings[2];
    settings[0].max_count = 1;
    settings[0].initial_count = 1;
    settings[0].address = D_00205B30;
    settings[1].max_count = 1;
    settings[1].initial_count = 1;
    settings[1].address = D_00205B40;
    D_001D01E0 = func_00190D60(&settings[0]);
    D_001D01E4 = func_00190D60(&settings[1]);
}
