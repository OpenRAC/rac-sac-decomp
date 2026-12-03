/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/localeconv.c
 */

/* newlib localeconv wrapper for the current reentrancy state. */
struct lconv;
struct _reent;

extern struct _reent *_impure_ptr;
extern struct lconv *func_0018DFA0(struct _reent *ptr);

struct lconv *func_0018DFE0(void) {
    return func_0018DFA0(_impure_ptr);
}
