/* Add__19AglPostProcMaskBase -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a new mask container, white and at full scale, to the mask list and
 * returns it.
 */

typedef struct APERGBA {
    unsigned char r, g, b, a;
} APERGBA;

typedef struct AglMaskContainer {
    struct AglMaterial *material;   /* 0x00 */
    char pad_04[0x20];
    APERGBA color;                  /* 0x24 */
    float scale;                    /* 0x28 */
    unsigned char field_2C;         /* 0x2C */
} AglMaskContainer;

typedef struct ApeArray {
    AglMaskContainer **items;   /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} ApeArray;

typedef struct AglPostProcMaskBase {
    char pad_00[0x14];
    ApeArray masks;             /* 0x14 */
} AglPostProcMaskBase;

extern const APERGBA _12ApeRGBAConst$WHITE;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int Append__t9ApeTArray1ZP16AglMaskContainerRCP16AglMaskContainer(ApeArray *self,
                                                                         AglMaskContainer *const *value);

static __inline__ void CreateMask(AglMaskContainer **out)
{
    *out = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(**out), 0, 16);
    (*out)->scale = 1.0f;
    (*out)->field_2C = 0;
    (*out)->color = _12ApeRGBAConst$WHITE;
}

AglMaskContainer *Add__19AglPostProcMaskBase(AglPostProcMaskBase *self)
{
    AglMaskContainer *mask;

    CreateMask(&mask);
    Append__t9ApeTArray1ZP16AglMaskContainerRCP16AglMaskContainer(&self->masks, &mask);
    return mask;
}
