/* Adapted from OpenRAC/rac2-decomp b56f1b617125, src/core/00120B38.c.
 * The source is distributed under GPL-3.0, retaining upstream notices. */

typedef unsigned short u16;
typedef signed char s8;
typedef signed long long s64;

/* The value is taken through a named s64 local: writing `(int)*(s64 *)p`
   directly folds the load into a 32-bit `lw`, while the local keeps retail's
   `ld` plus the truncdisi2 pair (dsll32/dsra32). */
extern char *func_001183B8(int, int);
extern void *func_00116688(int, void *, int);

/* Works out the stack frame of the caller, filling in its saved register data. */
char *func_00116790(int pc, char *udata, int sub_udata) {
    char *next_frame = func_001183B8(pc, sub_udata);
    int reg;
    s64 value;

    if (next_frame == 0)
        return 0;
    reg = *(u16 *)(next_frame + 0x298);
    if (*(s8 *)(udata + reg + 0x29C) != 0) {
        value = *(s64 *)func_00116688(reg, udata, 0);
        *(int *)next_frame = value;
    } else {
        *(int *)next_frame = *(int *)udata;
    }
    *(int *)next_frame += *(int *)(next_frame + 8);
    return next_frame;
}
