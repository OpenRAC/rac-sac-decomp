/* _$_10AglTexture -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: installs the texture vtable, logs a one-time warning on the
 * first destruction, then runs the base destructor.
 */

struct ApeLog;

struct AglTexture {
    char pad_000[0xC];
    const void *vtable;         /* 0x0C */
};

extern signed char D_FE_0022650E;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012B8C0[];
extern const char D_FE_0012B930[];
extern unsigned char _vt$10AglTexture[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);
extern void _$_14AglTextureBase(struct AglTexture *self, int flags);

void _$_10AglTexture(struct AglTexture *self, int flags)
{
    self->vtable = _vt$10AglTexture;
    if (!D_FE_0022650E) {
        D_FE_0022650E = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012B8C0, 0x28, D_FE_0012B930);
    }
    _$_14AglTextureBase(self, flags);
}
