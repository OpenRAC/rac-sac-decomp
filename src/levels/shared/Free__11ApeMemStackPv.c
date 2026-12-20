/* Free__11ApeMemStackPv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees a block: a pointer that lies in the stack is returned by moving
 * the stack base back to it, anything else goes to the memory pool.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_131AF8.c.
 */

struct ApeMemStack;

extern int IsAllocated__11ApeMemStackPv(struct ApeMemStack *self, void *ptr);
extern void SetBase__11ApeMemStackPv(struct ApeMemStack *self, void *base);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, int pool);

void Free__11ApeMemStackPv(struct ApeMemStack *self, void *ptr)
{
    if (IsAllocated__11ApeMemStackPv(self, ptr) != 0) {
        SetBase__11ApeMemStackPv(self, (char *)ptr - ApeAlign__H1ZUi_X01Ui_X01(4, 0x10));
    } else {
        _Free__6ApeMemPv10ApeMemPool(ptr, 0);
    }
}
