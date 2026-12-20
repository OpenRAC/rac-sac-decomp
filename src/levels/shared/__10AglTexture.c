/* __10AglTexture -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the texture class: runs the base constructor, installs the
 * class vtable and logs a one-time notice the first time it is reached.
 */

typedef struct AglTextureObj {
    unsigned char pad_00[0x0C];
    void *vt_0C;                 /* 0x0C */
} AglTextureObj;

extern void __14AglTextureBase(void *self);
extern char _vt$10AglTexture[];
extern signed char D_FE_0022650D;
extern char D_FE_00129BB8[];
extern char D_FE_0012B8C0[];
extern char D_FE_0012B910[];
extern void Printf__6ApeLogPCce(void *log, const char *format, ...);

void *__10AglTexture(void *self)
{
    __14AglTextureBase(self);
    ((AglTextureObj *)self)->vt_0C = _vt$10AglTexture;
    if (D_FE_0022650D == 0) {
        D_FE_0022650D = 1;
        Printf__6ApeLogPCce(D_FE_00129BB8, D_FE_0012B8C0, 0x1F, D_FE_0012B910);
    }
    return self;
}
