/* func_001170A8 -- 108 bytes.
 *
 * A function of the boot executable at 0x001170A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Matches a thrown C++ exception with a catch clause. Returns 0 when the
 * exception table is not of language 4. Returns the stored value for a catch-
 * all clause, marked by -1. Otherwise it compares the types, keeps a nonzero
 * result as the new stored value and returns the result.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__cplus_type_matcher.c.
 */

typedef struct Msg {
    char pad00[4];
    short kind;
} Msg;

typedef struct Obj {
    char pad00[8];
    int w08;
    int w0C;
    char pad10[0x28 - 0x10];
    int w28;
} Obj;

extern int func_00118730(int a, int b, int c);

int func_001170A8(Obj *o, int (*callback)(void), Msg *msg)
{
    int r;

    if (msg != 0 && msg->kind != 4) {
        return 0;
    }
    if (callback == (int (*)(void))-1) {
        return o->w08;
    }
    r = func_00118730(callback(), o->w0C, o->w28);
    if (r != 0) {
        o->w08 = r;
    }
    return r;
}
