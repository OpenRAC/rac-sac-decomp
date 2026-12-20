/* _$_10AglSubMesh -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: installs the sub-mesh vtable, logs a one-time warning on the
 * first destruction, then runs the base destructor.
 */

struct ApeLog;

struct AglSubMesh {
    char pad_000[0xC];
    const void *vtable;         /* 0x0C */
};

extern signed char D_FE_0022650F;
extern struct ApeLog D_FE_00129BB8;
extern const char D_FE_0012BF20[];
extern const char D_FE_0012BF70[];
extern unsigned char _vt$10AglSubMesh[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);
extern void _$_14AglSubMeshBase(struct AglSubMesh *self, int flags);

void _$_10AglSubMesh(struct AglSubMesh *self, int flags)
{
    self->vtable = _vt$10AglSubMesh;
    if (!D_FE_0022650F) {
        D_FE_0022650F = 1;
        Printf__6ApeLogPCce(&D_FE_00129BB8, D_FE_0012BF20, 0x26, D_FE_0012BF70);
    }
    _$_14AglSubMeshBase(self, flags);
}
