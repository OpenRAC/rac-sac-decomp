/* __24ApeAnimJointModifierNode -- 156 bytes. FE.REL 0x0E7C70 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x6C; 2 of 39 words differ.
 * Retail computes the quaternion argument address before storing the
 * derived vtable pointer, while the attempt stores the vtable first and
 * then forms the argument. Everything else matches; the mismatch class is
 * instruction scheduling of one store around a call's argument setup.
 *
 * Constructor for a joint-modifier animation node. It installs the base
 * vtable and zeroes the node fields, initialises an embedded array header
 * and calls the array Create routine, installs the derived vtable, builds
 * an identity rotation quaternion from the shared identity matrix, and
 * clears three trailing words.
 *
 * Reopen by passing the member address inline in the quaternion call
 * instead of through the rot local, keeping the derived vtable assignment
 * as the statement just before the call. The source already places the
 * vtable store there, so the inline address is the part that could move the
 * store relative to the argument setup.
 */
struct ApeAnimArrayHead {
    int w00;                                   /* 0x00 */
    short h04;                                 /* 0x04 */
    short h06;                                 /* 0x06 */
    int w08;                                   /* 0x08 */
    short h0C;                                 /* 0x0C */
    int w10;                                   /* 0x10 */
};

struct ApeAnimJointModifierNode {
    int w00;                                   /* 0x00 */
    int w04;                                   /* 0x04 */
    int w08;                                   /* 0x08 */
    struct ApeAnimArrayHead arr;               /* 0x0C */
    int w20;                                   /* 0x20 */
    void *vtable;                              /* 0x24 */
    char quat[0x30 - 0x28];                    /* 0x28 pad */
    char rot[0x40 - 0x30];                     /* 0x30 AQuat */
    int w40;                                   /* 0x40 */
    int w44;                                   /* 0x44 */
    int w48;                                   /* 0x48 */
};

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(void *array, unsigned int count, void *allocator, int flag);
extern void __5AQuatRC4AMtx(void *quat, const void *mtx);
extern char _vt$15ApeAnimTreeNode[];
extern char _vt$24ApeAnimJointModifierNode[];
extern const char _9AMtxConst$IDENTITY[];

struct ApeAnimJointModifierNode *__24ApeAnimJointModifierNode(struct ApeAnimJointModifierNode *self)
{
    struct ApeAnimArrayHead *arr;
    void *rot;

    self->vtable = _vt$15ApeAnimTreeNode;
    self->w00 = 0;
    self->w04 = 0;
    self->w08 = 0;
    arr = &self->arr;
    arr->w00 = 0;
    arr->h0C = 4;
    arr->h04 = 0;
    arr->h06 = 0;
    arr->w08 = 0;
    arr->w10 = 0;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(arr, 0, 0, 0);
    self->w20 = 0;
    rot = self->rot;
    self->vtable = _vt$24ApeAnimJointModifierNode;
    __5AQuatRC4AMtx(rot, _9AMtxConst$IDENTITY);
    self->w40 = 0;
    self->w44 = 0;
    self->w48 = 0;
    return self;
}
