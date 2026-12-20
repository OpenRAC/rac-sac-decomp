/* CreateAnimData__15AglMaterialBase -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates and constructs the material's animation data on first use.
 */

typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglMaterialBase {
    char pad_00[0x90];
    AglMaterialAnim *animData;  /* 0x90 */
} AglMaterialBase;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglMaterialAnim *__15AglMaterialAnim(void *self);

void CreateAnimData__15AglMaterialBase(AglMaterialBase *self)
{
    if (!self->animData)
        self->animData = __15AglMaterialAnim(_Alloc__6ApeMemUi10ApeMemPooli(0x98, 0, 16));
}
