/* func_L10_113B18 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the update hook of the object's attached item, then destroys the
 * object's animation context.
 */

struct LWANIM_Context;

extern void LWANIM_ContextDestroy__FP14LWANIM_Context(void *context);

struct FuncL10Vtbl {
    unsigned char pad_00[0x10];
    short baseOffset;                                     /* 0x10 */
    unsigned char pad_12[2];                              /* 0x12 */
    void (*update)(void *item);                           /* 0x14 */
};

struct FuncL10Item {
    unsigned char pad_00[0xC];                            /* 0x00 */
    const struct FuncL10Vtbl *vtbl;                       /* 0x0C */
};

void func_L10_113B18(char *self)
{
    struct FuncL10Item *item = *(struct FuncL10Item **)(self + 0x98);
    const struct FuncL10Vtbl *vtbl = item->vtbl;

    vtbl->update((char *)item + vtbl->baseOffset);
    LWANIM_ContextDestroy__FP14LWANIM_Context(self + 0x44);
}
