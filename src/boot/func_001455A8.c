/* func_001455A8 -- 64 bytes.
 *
 * A function of the boot executable at 0x001455A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00148778(self, &local) and returns its result if it is non-zero.
 * Otherwise it makes a virtual call through the object's sub-table at +0x18,
 * passing the adjusted object pointer and 1, and returns the result of that
 * call.
 */

typedef struct {
    char pad_000[0x18];
    void *sub_18;
} Base_001455A8;

typedef struct {
    char pad_000[0x30];
    short offset_30;
    int (*fn_34)(void *, int);
} Vtbl_001455A8;

extern int func_00148778(void *self, int *out);

int func_001455A8(void *self)
{
    int local;
    int result = func_00148778(self, &local);

    if (result != 0) {
        return result;
    }
    {
        Base_001455A8 *base = (Base_001455A8 *)local;
        Vtbl_001455A8 *vt = (Vtbl_001455A8 *)base->sub_18;

        return vt->fn_34((char *)base + vt->offset_30, 1);
    }
}
