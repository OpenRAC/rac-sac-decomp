/* _$_14AglTextureBase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the texture base: installs the texture base vtable, tears
 * down the embedded texture object at offset 0x38, then runs the base object
 * destructor.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/_$_13ApeEmitterDef.c.
 */

typedef struct AglTextureBase {
    char pad_00[0x0C];          /* 0x00 */
    void *vptr;                 /* 0x0C */
    char pad_10[0x28];          /* 0x10 */
    char texture[0x04];         /* 0x38 */
} AglTextureBase;

extern char _vt$14AglTextureBase[];
extern void agxTextureDestroy__FR10AgxTexture(void *texture);
extern void _$_10AgxTexture(void *texture, int in_charge);
extern void _$_10ApeBaseObj(AglTextureBase *self, int in_charge);

void _$_14AglTextureBase(AglTextureBase *self, int in_charge)
{
    self->vptr = _vt$14AglTextureBase;
    agxTextureDestroy__FR10AgxTexture(self->texture);
    _$_10AgxTexture(self->texture, 2);
    _$_10ApeBaseObj(self, in_charge);
}
