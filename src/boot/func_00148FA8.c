/* func_00148FA8 -- 108 bytes.
 *
 * A function of the boot executable at 0x00148FA8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks the object pointer with func_00149098 and passes the object and the
 * other arguments on to func_00149140. Returns the first error or 0.
 */

typedef struct Object Object;
typedef struct Usage Usage;

extern int func_00149098(void *self, void **out);
extern int func_00149140(Object *self, unsigned int mask, unsigned int event_mask, int *total, Usage *details);

int func_00148FA8(void *handle, unsigned int mask, unsigned int event_mask, int *total, Usage *details)
{
    void *self;
    int result = func_00149098(handle, &self);

    if (result) return result;
    return func_00149140(self, mask, event_mask, total, details);
}
