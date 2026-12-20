/* __10ApeZipFilePCc -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: runs the ApeFile base constructor, then sets the vtable and
 * clears the two trailing fields.
 *
 * Adapted from rac-sac-decomp src/levels/shared/__10AglSubMesh.c.
 */

struct ApeZipFile {
    unsigned char pad000[0x110];
    const void *vtbl;          /* 0x110 */
    unsigned char pad114[0x4]; /* 0x114 */
    unsigned int field118;     /* 0x118 */
    unsigned int field11C;     /* 0x11C */
};

extern const unsigned char _vt$10ApeZipFile[];
extern void *__7ApeFilePCc(void *self, const char *name);

struct ApeZipFile *__10ApeZipFilePCc(struct ApeZipFile *self, const char *name)
{
    __7ApeFilePCc(self, name);
    self->field11C = 0;
    self->vtbl = _vt$10ApeZipFile;
    self->field118 = 0;
    return self;
}
