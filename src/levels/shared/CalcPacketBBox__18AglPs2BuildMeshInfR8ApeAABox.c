/* CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding box of the vertices that go into the current packet.
 */

struct AgxVertexElement;
struct ApeAABox;

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AglPs2BuildMeshInf {
    char pad_00[0x18];
    const struct AgxVertexElement *posElement; /* 0x18 */
    char pad_1C[0x28];
    unsigned int firstVert;         /* 0x44 */
    unsigned int packetVerts;       /* 0x48 */
} AglPs2BuildMeshInf;

extern void ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(AglPs2BuildMeshInf *self,
    const struct AgxVertexElement *element, unsigned int index, float *x, float *y, float *z);
extern void Reset__8ApeAABoxRC5AVec3(struct ApeAABox *box, const AVec3 *point);
extern void ExpandTo__8ApeAABoxRC5AVec3(struct ApeAABox *box, const AVec3 *point);

static __inline__ AVec3 *SetPoint(AVec3 *point, float x, float y, float z)
{
    point->x = x;
    point->y = y;
    point->z = z;
    return point;
}

void CalcPacketBBox__18AglPs2BuildMeshInfR8ApeAABox(AglPs2BuildMeshInf *self, struct ApeAABox *box)
{
    unsigned int i;

    for (i = 0; i < self->packetVerts; i++) {
        AVec3 point;
        float x, y, z;

        ReadFloat3__18AglPs2BuildMeshInfPC16AgxVertexElementUiRfN23(self, self->posElement,
            self->firstVert + i, &x, &y, &z);
        if (i == 0)
            Reset__8ApeAABoxRC5AVec3(box, SetPoint(&point, x, y, z));
        else
            ExpandTo__8ApeAABoxRC5AVec3(box, SetPoint(&point, x, y, z));
    }
}
