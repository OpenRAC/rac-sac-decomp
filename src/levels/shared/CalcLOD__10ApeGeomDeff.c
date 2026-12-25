/* CalcLOD__10ApeGeomDeff -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the first level of detail whose distance lies beyond the given one, or
 * null when the object is too far away.
 */

typedef struct AglTopology AglTopology;

typedef struct ApeGeomLOD {
    AglTopology *topology;                  /* 0x00 */
    float distance;                         /* 0x04 */
} ApeGeomLOD;

typedef struct ApeGeomDef {
    char pad_00[0x70];
    unsigned char lodCount;                 /* 0x70 */
    char pad_71[0x0B];
    ApeGeomLOD lods[4];                     /* 0x7C */
} ApeGeomDef;

static __inline__ ApeGeomLOD *GetLOD(ApeGeomDef *self, unsigned int index)
{
    return &self->lods[index];
}

ApeGeomLOD *CalcLOD__10ApeGeomDeff(ApeGeomDef *self, float distance)
{
    unsigned int count = self->lodCount;
    unsigned int i;

    for (i = 0; i < count; i++) {
        ApeGeomLOD *lod = GetLOD(self, i);

        if (lod->distance - distance > 0.0f) return lod;
    }
    return 0;
}
