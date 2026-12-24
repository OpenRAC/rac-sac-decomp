/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/00127260.c. */

typedef int s32;

/* The arguments that func_0018F008 passes are ignored. */

/* cflags: -mno-split-addresses */
int *func_00184660(void);

s32 func_00191420(s32 fd, s32 off, s32 whence) {
    *func_00184660() = 5;
    return -1;
}
