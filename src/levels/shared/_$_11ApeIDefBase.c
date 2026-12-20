/* _$_11ApeIDefBase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the definition base: installs the base virtual table, destroys
 * the owned sub-object through its virtual destructor and clears the pointer,
 * then runs the base object destructor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_13AglLoadScreen.c.
 */

typedef struct ApeIDefBase ApeIDefBase;
typedef struct ApeIDefChild ApeIDefChild;
typedef struct ApeIDefChildVT ApeIDefChildVT;

struct ApeIDefChildVT
{
    char pad_00[0x10];
    short baseOffset;                               /* 0x10 */
    void (*destroy)(void *object, int flags);       /* 0x14 */
};

struct ApeIDefChild
{
    const ApeIDefChildVT *vtable;                   /* 0x00 */
};

struct ApeIDefBase
{
    char pad_00[0x0C];
    const void *vtable;                             /* 0x0C */
    char pad_10[0x6C - 0x10];
    ApeIDefChild *child;                            /* 0x6C */
};

extern unsigned char _vt$11ApeIDefBase[];
extern void _$_10ApeBaseObj(void *self, int flags);

void _$_11ApeIDefBase(ApeIDefBase *self, int flags)
{
    self->vtable = _vt$11ApeIDefBase;
    if (self->child) {
        const ApeIDefChildVT *vt = self->child->vtable;
        vt->destroy((char *)self->child + vt->baseOffset, flags);
        self->child = 0;
    }
    _$_10ApeBaseObj(self, flags);
}
