/* Reset__10ApeGeomDef -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a geometry definition to its default state: zeroed bounds and
 * position, cleared flags, a small tolerance and no skeleton.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Reset__11ApeLightDef.c.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApeGeomDef {
    char pad_00[0x10];
    unsigned char bounds[0x20]; /* 0x10: ApeAABox */
    float position[4];          /* 0x30 */
    unsigned char unk_40;
    char pad_41[0x1F];
    unsigned int hash; /* 0x60 */
    int unk_64;
    int unk_68;
    int unk_6C;
    unsigned char unk_70;
    char pad_71[3];
    float tolerance; /* 0x74 */
    int unk_78;
    char pad_7C[0x20];
    void *skeleton; /* 0x9C: ApeTRefPtr<ApeSkeletonDef> */
} ApeGeomDef;

extern const AVec3 _10AVec3Const$ZERO;
extern float _10AVec4Const$ZERO[];
extern void Reset__8ApeAABoxRC5AVec3(void *self, const AVec3 *point);
extern void **__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(void **self, void *skeleton);

void Reset__10ApeGeomDef(ApeGeomDef *self)
{
    float *dst;
    const float *src;

    Reset__8ApeAABoxRC5AVec3(self->bounds, &_10AVec3Const$ZERO);
    dst = self->position;
    src = _10AVec4Const$ZERO;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    self->hash = 0;
    self->unk_64 = 0;
    self->unk_40 = 0;
    self->unk_68 = 0;
    self->unk_6C = 0;
    self->unk_70 = 0;
    self->tolerance = 1.0e-5f;
    self->unk_78 = 0;
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(&self->skeleton, 0);
}
