/* Adapted from OpenRAC/rac4-decomp 0860662c5e1c, src/core/0012AFE0.c.
 * Preserve the upstream notices accompanying the C source. */

typedef int s32;

// Runs a helper, passes D_0016472C to another, then reports success.
// The callers pass an operation number, which is ignored.
extern s32 D_001D01AC[];

void func_001959B8(void);
void func_00190DA0(s32 arg0);

s32 func_00195A10(s32 operation) {
        func_001959B8();
        func_00190DA0(D_001D01AC[0]);
        return 0;
}
