/* GetNULL__26AglSubMeshRenderParamsBase -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the shared null sub-mesh render parameter block, allocating and
 * zeroing it on first use.
 */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int c, unsigned int n);

/* the function-local static pointer; its symbol name is not a C identifier */
extern void *D_FE_0025670C;

void *GetNULL__26AglSubMeshRenderParamsBase(void)
{
    if (D_FE_0025670C == 0)
        D_FE_0025670C = memset(_Alloc__6ApeMemUi10ApeMemPooli(0x70, 0, 0x10), 0, 0x70);
    return D_FE_0025670C;
}
