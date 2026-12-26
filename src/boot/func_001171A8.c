/* __cp_pop_exception -- 196 bytes.
 *
 * A function of the boot executable at 0x001171A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Drops one handler reference of a C++ exception record. When none is left and
 * the record is not the current uncaught one, unlinks it from the exception
 * list, runs its cleanup on the thrown value and frees the record, and the
 * value too unless it is a pointer. Terminates the program when the record is
 * not in the list.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/__cp_pop_exception.c.
 */

typedef struct cp_eh_info {
    void *match_function;
    short language;
    short version;
    void *value;
    void *type;
    void (*cleanup)(void *, int);
    int caught;
    struct cp_eh_info *next;
    int pad1C;
    long handlers;
    void *original_value;
} cp_eh_info;

extern cp_eh_info **func_001160A0(void);
extern int func_00118BF8(void *p);
extern void func_00117088(void *p);
extern void terminate__Fv(void) __attribute__((noreturn));

void __cp_pop_exception(cp_eh_info *p) {
    cp_eh_info **q = func_001160A0();

    p->handlers--;
    if (p->handlers != 0) {
        return;
    }
    if (p == *q && p->caught == 0) {
        return;
    }
    for (; *q != 0; q = &(*q)->next) {
        if (*q == p) {
            break;
        }
    }
    if (*q == 0) {
        terminate__Fv();
    }
    *q = p->next;
    if (p->cleanup != 0) {
        p->cleanup(p->value, 2);
    }
    if (!func_00118BF8(p->type)) {
        func_00117088(p->original_value);
    }
    func_00117088(p);
}
