/* __11ApeFreeList -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the free list: installs the class vtable, resets the
 * three embedded linked lists, clears the count and installs the
 * secondary vtable. Returns the object.
 */

struct ApeFreeList;

extern char _vt$11ApeFreeList[];
extern char D_FE_0012E6E0[];
extern void Reset__8ApeLList(void *self);

/* struct ApeFreeList: 0x00/0x0C/0x18 = embedded linked lists,
 * 0x24 = count, 0x34 = secondary vtable, 0x38 = primary vtable. */
struct ApeFreeList {
    unsigned char list_00[0x0C];                          /* 0x00 */
    unsigned char list_0C[0x0C];                          /* 0x0C */
    unsigned char list_18[0x0C];                          /* 0x18 */
    int count;                                            /* 0x24 */
    unsigned char pad_28[0x0C];                           /* 0x28 */
    char *vt_34;                                          /* 0x34 */
    char *vt_38;                                          /* 0x38 */
};

struct ApeFreeList *__11ApeFreeList(struct ApeFreeList *self)
{
    self->vt_38 = _vt$11ApeFreeList;
    Reset__8ApeLList(self);
    Reset__8ApeLList((char *)self + 0x0C);
    Reset__8ApeLList((char *)self + 0x18);
    self->count = 0;
    self->vt_34 = D_FE_0012E6E0;
    return self;
}
