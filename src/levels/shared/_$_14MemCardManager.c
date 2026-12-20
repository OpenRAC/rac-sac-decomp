/* _$_14MemCardManager -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Memory card manager destructor: clears the singleton pointer, destroys the
 * embedded state list and, when the in-charge flag is set, frees the object.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_Q212Shader_Debug22AglShaderProfile_Debug.c.
 */

extern void *_14MemCardManager$s_singletonInstance;
extern void _$_t12ApeFixedList1Z10MCMgrState(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_14MemCardManager(char *self, int flags)
{
    _14MemCardManager$s_singletonInstance = 0;
    _$_t12ApeFixedList1Z10MCMgrState(self + 0x6F4, 2);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
