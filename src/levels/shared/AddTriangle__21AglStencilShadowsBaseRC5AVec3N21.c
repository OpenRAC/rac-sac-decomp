/* AddTriangle__21AglStencilShadowsBaseRC5AVec3N21 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends the three corners of a triangle to the shadow vertex buffer.
 */

typedef struct ShadowVertex {
    float v[3];                     /* 0x00 */
} ShadowVertex;

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} __attribute__((aligned(16))) AVec3;

typedef struct AglStencilShadowsBase {
    ShadowVertex *vertex;           /* 0x00, next free vertex */
} AglStencilShadowsBase;

static __inline__ void SetCoord(AglStencilShadowsBase *self, int axis, float value)
{
    self->vertex->v[axis] = value;
}

static __inline__ void AddVertex(AglStencilShadowsBase *self, const AVec3 *pos)
{
    SetCoord(self, 0, pos->x);
    SetCoord(self, 1, pos->y);
    SetCoord(self, 2, pos->z);
    self->vertex++;
}

void AddTriangle__21AglStencilShadowsBaseRC5AVec3N21(AglStencilShadowsBase *self, const AVec3 *a,
                                                     const AVec3 *b, const AVec3 *c)
{
    AddVertex(self, a);
    AddVertex(self, b);
    AddVertex(self, c);
}
