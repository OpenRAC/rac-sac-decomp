/* _$_13AglLoadScreen -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the load screen: installs the base virtual table, destroys
 * the owned sub-object through its virtual destructor, clears a field of the
 * engine singleton and, when the deleting flag is set, frees the object.
 */

typedef struct AglLoadScreen AglLoadScreen;
typedef struct AglLoadScreenChild AglLoadScreenChild;
typedef struct AglLoadScreenChildVT AglLoadScreenChildVT;
typedef struct ApeSingleton ApeSingleton;

struct AglLoadScreenChildVT
{
    char pad_00[0x10];
    short baseOffset;                               /* 0x10 */
    void (*destroy)(void *object, int flags);       /* 0x14 */
};

struct AglLoadScreenChild
{
    char pad_00[0x0C];
    const AglLoadScreenChildVT *vtable;             /* 0x0C */
};

struct AglLoadScreen
{
    AglLoadScreenChild *child;                      /* 0x00 */
    char pad_04[0x10];
    const void *vtable;                             /* 0x14 */
};

struct ApeSingleton
{
    char pad_00[0x14];
    int field14;                                    /* 0x14 */
};

extern unsigned char _vt$13AglLoadScreen[];
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);
extern ApeSingleton *Inst__3Ape(void);

void _$_13AglLoadScreen(AglLoadScreen *self, int flags)
{
    self->vtable = _vt$13AglLoadScreen;
    if (self->child) {
        const AglLoadScreenChildVT *vt = self->child->vtable;
        vt->destroy((char *)self->child + vt->baseOffset, flags);
    }
    Inst__3Ape()->field14 = 0;
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
