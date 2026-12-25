/* AddLOD__10ApeGeomDefP11AglTopologyf -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a level of detail: a topology and the distance up to which it is used.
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

static __inline__ void SetLOD(ApeGeomLOD *lod, AglTopology *topology, float distance)
{
    lod->topology = topology;
    lod->distance = distance;
}

void AddLOD__10ApeGeomDefP11AglTopologyf(ApeGeomDef *self, AglTopology *topology, float distance)
{
    int count = self->lodCount;
    int index = count++;

    self->lodCount = count;
    SetLOD(&self->lods[index], topology, distance);
}
