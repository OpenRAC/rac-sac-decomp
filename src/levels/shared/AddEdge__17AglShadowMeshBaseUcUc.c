/* AddEdge__17AglShadowMeshBaseUcUc -- 1620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds an edge of the last triangle to the edge list. When the edge is already
 * there, the triangle is recorded as its second neighbour instead, unless both
 * triangles are the same.
 */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Bool8 {
    u8 value;
} Bool8;

#define NO_TRIANGLE 0xBFF

typedef struct AVec3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} __attribute__((aligned(16))) AVec3;

typedef struct ShadowEdge {
    unsigned int triangle : 14; /* first index of the triangle that added the edge */
    unsigned int neighbour : 14; /* first index of the triangle on the other side */
    unsigned int start : 2;     /* corners of the first triangle */
    unsigned int end : 2;
} ShadowEdge;

typedef struct AglShadowMeshBase {
    const void *vtbl;           /* 0x0000 */
    ShadowEdge edges[0x2001];   /* 0x0004 */
    u16 edgeCount;              /* 0x8008 */
    AVec3 *vertices;            /* 0x800C */
    int unk_8010;               /* 0x8010 */
    u16 *indices;               /* 0x8014 */
    u16 indexCount;             /* 0x8018 */
} AglShadowMeshBase;

static __inline__ AVec3 *ConstructVec(AVec3 *self)
{
    return self;
}

static __inline__ AVec3 *ConstructVecs(AVec3 *vecs, int last)
{
    AVec3 *vec = vecs;

    for (; last != -1; last--) {
        ConstructVec(vec);
        vec++;
    }
    return vecs;
}

static __inline__ AVec3 *CopyVec(AVec3 *self, const AVec3 *other)
{
    float x = other->x;
    float y = other->y;
    float z = other->z;

    self->x = x;
    self->y = y;
    self->z = z;
    return self;
}

static __inline__ u8 NearlyEqual(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ u8 SameVec(const AVec3 *a, const AVec3 *b)
{
    Bool8 same;
    float epsilon = 0.00001f;

    same.value = 0;
    if (NearlyEqual(a->x, b->x, epsilon) && NearlyEqual(a->y, b->y, epsilon) && NearlyEqual(a->z, b->z, epsilon))
        same.value = 1;
    return same.value;
}

void AddEdge__17AglShadowMeshBaseUcUc(AglShadowMeshBase *self, u8 start, u8 end)
{
    AVec3 corners[3];
    AVec3 others[3];
    u8 k;
    u16 i;

    ConstructVecs(corners, 2);
    ConstructVecs(others, 2);

    for (k = 0; k < 3; k++)
        CopyVec(&corners[k], &self->vertices[self->indices[self->indexCount + k - 3]]);

    for (i = 0; i < self->edgeCount; i++) {
        int triangle = self->edges[i].triangle;
        u8 j;

        for (j = 0; j < 3; j++)
            CopyVec(&others[j], &self->vertices[self->indices[triangle + j]]);

        if ((SameVec(&corners[start], &others[self->edges[i].start]) &&
             SameVec(&corners[end], &others[self->edges[i].end])) ||
            (SameVec(&corners[start], &others[self->edges[i].end]) &&
             SameVec(&corners[end], &others[self->edges[i].start]))) {
            if (!SameVec(&corners[(start | end) ^ 3], &others[(self->edges[i].start | self->edges[i].end) ^ 3])) {
                if (self->indexCount - 3 != triangle)
                    self->edges[i].neighbour = self->indexCount - 3;
            }
            return;
        }
    }

    self->edges[self->edgeCount].triangle = self->indexCount - 3;
    self->edges[self->edgeCount].start = start;
    self->edges[self->edgeCount].end = end;
    self->edges[self->edgeCount].neighbour = NO_TRIANGLE;
    self->edgeCount++;
}
