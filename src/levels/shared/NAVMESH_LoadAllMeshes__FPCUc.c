/* NAVMESH_LoadAllMeshes__FPCUc -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates the table of navigation meshes and loads every mesh of the file,
 * if the file has the expected version.
 */

typedef struct NavMesh {
    char unk_00[0x14];
} NavMesh;

typedef struct NavMeshEntry {
    char unk_00[0x20];
    unsigned int dataOffset;                /* 0x20 */
} NavMeshEntry;

typedef struct NavMeshFile {
    unsigned int magic;                     /* 0x00 */
    unsigned int version;                   /* 0x04 */
    unsigned int meshCount;                 /* 0x08 */
    NavMeshEntry entries[1];                /* 0x0C */
} NavMeshFile;

typedef struct NavMeshTable {
    NavMesh *meshes;                        /* 0x00 */
} NavMeshTable;

extern NavMeshTable D_L01_0031C588;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void func_L01_041360(const NavMeshEntry *entry, const unsigned char *data);

static __inline__ void *AllocBytes(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ void AllocMeshes(NavMeshTable *table, unsigned int count)
{
    table->meshes = AllocBytes(count * sizeof(NavMesh));
}

void NAVMESH_LoadAllMeshes__FPCUc(const unsigned char *data)
{
    const NavMeshFile *file = (const NavMeshFile *)data;
    const NavMeshEntry *entry = file->entries;
    unsigned int i;

    if (file->version == 6) {
        AllocMeshes(&D_L01_0031C588, file->meshCount);
        for (i = 0; i < file->meshCount; i++) {
            func_L01_041360(entry, data + entry->dataOffset);
            entry++;
        }
    }
}
