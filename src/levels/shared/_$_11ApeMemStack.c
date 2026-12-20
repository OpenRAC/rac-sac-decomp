/* _$_11ApeMemStack -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the memory stack: releases the stack's storage, then frees
 * the object itself when the in-charge flag is set.
 */

extern void FreeStack__11ApeMemStack(void *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

void _$_11ApeMemStack(void *self, int in_charge)
{
    FreeStack__11ApeMemStack(self);
    if (in_charge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
