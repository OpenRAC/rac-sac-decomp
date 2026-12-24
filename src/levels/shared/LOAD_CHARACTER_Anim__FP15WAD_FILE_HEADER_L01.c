/* LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the animated model stored in a loaded file. The first time, it checks
 * the version and turns every offset of the meshes into a pointer; later calls
 * only clear the top bit of a word in each part. Returns the model or 0.
 * The original also tests the address of the header inside the file against 0,
 * although the file was already tested and the address can never be 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_12BF28.c.
 */
typedef struct {
    int meshes;              /* 0x00: offset, then pointer */
    float version;           /* 0x04 */
    unsigned char meshCount; /* 0x08 */
} ModelHeader;

typedef struct {
    char pad_00[0x8];
    int parts;                   /* 0x08: offset, then pointer */
    int lists[6];                /* 0x0C: offsets, then pointers */
    char pad_24[0x2F - 0x24];
    unsigned char listCounts[6]; /* 0x2F */
    unsigned char partCount;     /* 0x35 */
    char pad_36[0x40 - 0x36];
} ModelMesh;

typedef struct {
    char pad_00[0x28];
    unsigned int field_28; /* 0x28 */
    char pad_2C[0x70 - 0x2C];
} ModelPart;

typedef struct {
    char pad_00[0xC];
    int data; /* 0x0C: offset, then pointer */
} ModelListEntry;

typedef struct {
    char pad_00[0x7C];
    ModelHeader *model;  /* 0x7C */
    char pad_80[0xC0 - 0x80];
    ModelHeader header;  /* 0xC0 */
} WAD_FILE_HEADER;

ModelHeader *LOAD_CHARACTER_Anim__FP15WAD_FILE_HEADER(WAD_FILE_HEADER *file)
{
    ModelHeader *header;
    ModelMesh *mesh;
    ModelListEntry *entry;
    unsigned int i;
    unsigned int j;
    unsigned int k;

    if (file == 0) {
        return 0;
    }
    header = &file->header;
    if (file->model != 0) {
        ModelMesh *mesh = (ModelMesh *)file->header.meshes;
        ModelMesh *meshEnd;
        ModelPart *part;
        ModelPart *partEnd;

        meshEnd = mesh + header->meshCount;
        for (; mesh < meshEnd; mesh++) {
            if (mesh->parts != 0) {
                part = (ModelPart *)mesh->parts;
                partEnd = part + mesh->partCount;
                for (; part < partEnd; part++) {
                    part->field_28 &= 0x7FFFFFFF;
                }
            }
        }
        return file->model;
    }
    if (header == 0) {
        return 0;
    }
    if (header->version != 15.0f) {
        return 0;
    }
    header->meshes += (int)header;
    for (i = 0; i < header->meshCount; i++) {
        mesh = (ModelMesh *)header->meshes + i;
        for (j = 0; j < 6; j++) {
            if (mesh->lists[j] != 0) {
                mesh->lists[j] += (int)header;
                for (k = 0; k < mesh->listCounts[j]; k++) {
                    entry = (ModelListEntry *)mesh->lists[j];
                    entry += k;
                    entry->data += (int)header;
                }
            }
        }
        if (mesh->parts != 0) {
            mesh->parts += (int)header;
        }
    }
    file->model = header;
    return header;
}
