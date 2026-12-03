/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/before__C9type_infoRC9type_info.c
 */

/* func_00118708 0x01E99F80..0x01E99FA8 */
typedef struct __type_info {
    const char *name;
    void *vtable;
} __type_info;

extern int func_00184C34(const char *a, const char *b);

int func_00118708(const __type_info *a, const __type_info *b) {
    return func_00184C34(a->name, b->name) < 0;
}
