/* ReadBones__18AglPs2BuildMeshInfUiUiRPUcT3 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the bone entry for the given index in the PS2 build mesh data and
 * returns two pointers into the mesh base, one per bone table.
 */

struct AglPs2Stride {
    char pad_00[4];
    unsigned short stride;  /* 0x04 */
};

struct AglPs2BoneTable {
    char pad_00[8];
    unsigned char offset;   /* 0x08 */
};

struct AglPs2BuildMeshInf {
    char pad_00[8];
    char *base;                         /* 0x08 */
    unsigned short *indices;            /* 0x0C */
    char pad_10[4];
    struct AglPs2Stride *strideInf;     /* 0x14 */
    char pad_18[0x10];
    struct AglPs2BoneTable *table28;    /* 0x28 */
    struct AglPs2BoneTable *table2C;    /* 0x2C */
};

extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

void ReadBones__18AglPs2BuildMeshInfUiUiRPUcT3(struct AglPs2BuildMeshInf *self, unsigned int unused,
                                               unsigned int index, unsigned char **out1,
                                               unsigned char **out2)
{
    unsigned int bone;

    bone = self->indices[index] & 0x7FFF;
    *out1 = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                        (self->strideInf->stride & 0x7FFF) * bone + self->table28->offset);
    *out2 = ApePtrAdd__H1Zv_PX01Ui_PX01(self->base,
                                        (self->strideInf->stride & 0x7FFF) * bone + self->table2C->offset);
}
