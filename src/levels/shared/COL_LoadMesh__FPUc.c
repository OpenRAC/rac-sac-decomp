/* COL_LoadMesh__FPUc -- 824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a collision mesh over a loaded "COL " file: the vertex, triangle and
 * grid data stay in the file, and each triangle's surface hash is replaced by
 * the flags and index of its surface type. Returns null when the file is not
 * usable.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    unsigned short vertex[3];       /* 0x00 */
    char pad_06[0x42];
    union {
        unsigned int hash;          /* as stored in the file */
        struct {
            unsigned short flags;
            unsigned short type;
        } info;                     /* once loaded */
    } surface;                      /* 0x48 */
} ColFileTriangle;                  /* 0x4C */

typedef struct {
    char magic[4];                  /* 0x00 */
    int version;                    /* 0x04 */
    int vertexCount;                /* 0x08 */
    int triangleCount;              /* 0x0C */
    int unk_10;
    int cellCount;                  /* 0x14 */
    int cellsX, cellsY, cellsZ;     /* 0x18 */
    VEC3 cellSize;                  /* 0x24 */
    VEC3 mins;                      /* 0x30 */
    VEC3 maxs;                      /* 0x3C */
    VEC4 sphere;                    /* 0x48 */
    unsigned char data[1];          /* 0x58 */
} ColFileHeader;

typedef struct {
    int vertexCount;                /* 0x00 */
    int triangleCount;              /* 0x04 */
    VEC3 *vertices;                 /* 0x08 */
    ColFileTriangle *triangles;     /* 0x0C */
    unsigned short *cellSizes;      /* 0x10 */
    unsigned short **cells;         /* 0x14 */
    unsigned short *cellData;       /* 0x18 */
    int cellCount;                  /* 0x1C */
    int cellsX, cellsY, cellsZ;     /* 0x20 */
    VEC3 cellSize;                  /* 0x2C */
    VEC3 mins;                      /* 0x38 */
    VEC3 maxs;                      /* 0x44 */
    VEC3 extent;                    /* 0x50 */
    VEC4 sphere;                    /* 0x5C */
    int unk_6C;
} CollisionMesh;                    /* 0x70 */

typedef struct {
    unsigned int hash;              /* 0x00 */
    unsigned short flags;           /* 0x04 */
    char pad_06[0xA];
} CollisionSurfaceTypeDef;          /* 0x10 */

extern struct { CollisionSurfaceTypeDef *p; } G_collisionSurfaceTypeDefs;
extern const char D_L01_002BA858[];   /* "COL " */
extern struct { int value; } G_nCollisionSurfaceTypes;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int memcmp(const void *a, const void *b, unsigned int n);
extern void COL_ReleaseMesh__FP13CollisionMesh(CollisionMesh *mesh);

static __inline__ void *AllocBytes(unsigned int size)
{
    return size ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

CollisionMesh *COL_LoadMesh__FPUc(unsigned char *file)
{
    unsigned int unknown[256];
    ColFileHeader *header;
    CollisionMesh *mesh;
    unsigned short *cell;
    int loaded;
    int unknownCount;
    int i;

    if (!G_collisionSurfaceTypeDefs.p)
        return 0;
    mesh = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(CollisionMesh), 0, 0x10);
    if (!mesh)
        return 0;
    header = (ColFileHeader *)file;
    mesh->vertices = 0;
    mesh->triangles = 0;
    mesh->cellSizes = 0;
    mesh->cells = 0;
    mesh->cellData = 0;
    mesh->unk_6C = 0;
    loaded = 0;
    file = header->data;

    if (memcmp(header->magic, D_L01_002BA858, 4) == 0 && header->version == 8 && header->triangleCount != 0) {
        mesh->vertices = (VEC3 *)file;
        file += header->vertexCount * sizeof(VEC3);
        mesh->triangles = (ColFileTriangle *)file;
        file += header->triangleCount * sizeof(ColFileTriangle);
        if (header->cellCount != 0) {
            int i;

            mesh->cellCount = header->cellCount;
            mesh->cellData = (unsigned short *)file;
            file += header->cellCount * sizeof(unsigned short);
            mesh->cellSizes = mesh->cellData;
            mesh->cells = AllocBytes(header->cellCount * sizeof(unsigned short *));
            if (!mesh->cells)
                goto done;
            cell = mesh->cellSizes + header->cellCount;
            for (i = 0; i < header->cellCount; i++) {
                mesh->cells[i] = cell;
                cell += mesh->cellSizes[i];
            }
        }
        mesh->cellsX = header->cellsX;
        mesh->cellsY = header->cellsY;
        mesh->cellsZ = header->cellsZ;
        mesh->cellSize = header->cellSize;
        mesh->mins = header->mins;
        mesh->maxs = header->maxs;
        mesh->sphere = header->sphere;
        Subtract(&mesh->extent, &mesh->maxs, &mesh->mins);
        mesh->vertexCount = header->vertexCount;
        mesh->triangleCount = header->triangleCount;

        unknownCount = 0;
        for (i = 0; i < mesh->triangleCount; i++) {
            ColFileTriangle *triangle = &mesh->triangles[i];
            int j;

            for (j = 0;; j++) {
                if (j >= G_nCollisionSurfaceTypes.value || triangle->surface.hash < G_collisionSurfaceTypeDefs.p[j].hash) {
                    int k = 0;

                    if (unknownCount < 256) {
                        for (;; k++) {
                            if (k >= unknownCount) {
                                unknown[unknownCount++] = triangle->surface.hash;
                                break;
                            }
                            if (triangle->surface.hash == unknown[k])
                                break;
                        }
                    }
                    triangle->surface.info.type = 0;
                    triangle->surface.info.flags = 0;
                    goto next;
                }
                if (triangle->surface.hash == G_collisionSurfaceTypeDefs.p[j].hash) {
                    triangle->surface.info.type = j;
                    triangle->surface.info.flags = G_collisionSurfaceTypeDefs.p[j].flags;
                    goto next;
                }
            }
        next:;
        }
        loaded = 1;
    }
done:
    if (!loaded) {
        COL_ReleaseMesh__FP13CollisionMesh(mesh);
        return 0;
    }
    return mesh;
}
