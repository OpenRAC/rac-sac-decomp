/* GetFxHandler__18AglPostProcMgrBase -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts a new post-process effect handler, allocates a post-process
 * container from the 16-byte aligned pool, constructs its base and installs
 * the container's vtable, then returns it.
 */

extern unsigned char _18AglPostProcMgrBase$s_numOfFxHandlers;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void __24AglPostProcContainerBase(void *self);
extern char _vt$20AglPostProcContainer[];

void *GetFxHandler__18AglPostProcMgrBase(void)
{
    char *container;

    _18AglPostProcMgrBase$s_numOfFxHandlers++;
    container = _Alloc__6ApeMemUi10ApeMemPooli(0x17E0, 0, 0x10);
    __24AglPostProcContainerBase(container);
    *(char **)(container + 0x17D4) = _vt$20AglPostProcContainer;
    return container;
}
