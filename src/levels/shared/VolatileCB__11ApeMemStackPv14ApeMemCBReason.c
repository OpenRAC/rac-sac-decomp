/* VolatileCB__11ApeMemStackPv14ApeMemCBReason -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Memory callback of the stack: reason 0 frees the stack, reason 1 allocates it
 * and any other reason is ignored.
 */

struct ApeMemStack;

extern void FreeStack__11ApeMemStack(struct ApeMemStack *self);
extern void AllocStack__11ApeMemStack(struct ApeMemStack *self);

void VolatileCB__11ApeMemStackPv14ApeMemCBReason(void *stack, int reason)
{
    switch (reason) {
    case 0:
        FreeStack__11ApeMemStack(stack);
        break;
    case 1:
        AllocStack__11ApeMemStack(stack);
        break;
    }
}
