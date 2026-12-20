/* _$_25AglPostProcScreenWarpBase -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the screen-warp post-process: installs the base virtual
 * table, destroys the owned sub-object through its own virtual destructor,
 * switches to the interface table and, when the deleting flag is set, frees
 * the object.
 */

typedef struct AglPostProcScreenWarpBase AglPostProcScreenWarpBase;
typedef struct AglPostProcChild AglPostProcChild;
typedef struct AglPostProcChildVT AglPostProcChildVT;

struct AglPostProcChildVT
{
    char pad_00[0x10];
    short baseOffset;                               /* 0x10 */
    void (*destroy)(void *object, int flags);       /* 0x14 */
};

struct AglPostProcChild
{
    char pad_00[0x0C];
    const AglPostProcChildVT *vtable;               /* 0x0C */
};

struct AglPostProcScreenWarpBase
{
    char pad_00[0x10];
    const void *vtable;                             /* 0x10 */
    AglPostProcChild *child;                        /* 0x14 */
};

extern unsigned char _vt$25AglPostProcScreenWarpBase[];
extern unsigned char _vt$12AglIPostProc[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self, int flags)
{
    self->vtable = _vt$25AglPostProcScreenWarpBase;
    if (self->child) {
        const AglPostProcChildVT *vt = self->child->vtable;
        vt->destroy((char *)self->child + vt->baseOffset, flags);
    }
    self->vtable = _vt$12AglIPostProc;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
