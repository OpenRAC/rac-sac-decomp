/* func_L01_1194C0 -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the draw lists of the crates close to the camera. The area is split into
 * cells; when the camera enters another cell, the old lists are emptied and every
 * crate that is there and at rest gets an entry in the list of its form.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 {
    VEC4 right;                         /* 0x00 */
    VEC4 up;                            /* 0x10 */
    VEC4 forward;                       /* 0x20 */
    VEC4 pos;                           /* 0x30 */
} MATRIX4;

typedef struct CrateInstance {
    union {
        unsigned int word;
        struct {
            unsigned char rgb[3];
            unsigned char crate;        /* 0x03 */
        } bytes;
    } color;                            /* 0x00 */
    VEC3 center;                        /* 0x04 */
} CrateInstance;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[4];
    unsigned char form;                 /* 0x44 */
    char pad_45[7];
    CrateInstance *instance;            /* 0x4C */
    char pad_50[0x14];
    int flags;                          /* 0x64 */
    char pad_68[0x10];
    unsigned char bits;                 /* 0x78 */
    char pad_79[7];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                        /* 0x0C */
    char pad_10[0x38];
    unsigned char numSlots;             /* 0x48 */
} MobyType;

typedef struct CrateSlot {
    VEC3 center;                        /* 0x00 */
    char pad_0C[8];
    CrateInstance *instances;           /* 0x14 */
    int count;                          /* 0x18 */
    char pad_1C[4];
} CrateSlot;

typedef struct CrateShared_Troupe {
    char pad_00[4];
    MobyType *type;                     /* 0x04 */
    CrateSlot *slots;                   /* 0x08 */
    char pad_0C[4];
    unsigned short *cellStarts;         /* 0x10 */
    unsigned char *cellCrates;          /* 0x14 */
    int columns;                        /* 0x18 */
    int rows;                           /* 0x1C */
    float cornerX;                      /* 0x20 */
    float cornerZ;                      /* 0x24 */
    char pad_28[8];
    float columnsPerUnit;               /* 0x30 */
    float rowsPerUnit;                  /* 0x34 */
    int cell;                           /* 0x38 */
    char pad_3C[8];
    unsigned int color;                 /* 0x44 */
} CrateShared_Troupe;

extern MATRIX4 g_cam_worldMat;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ int Clamp(int value, int low, int high)
{
    value = value < high ? value : high;
    return value > low - 1 ? value : low;
}

void func_L01_1194C0(CrateShared_Troupe *troupe)
{
    int row = Clamp((int)((g_cam_worldMat.pos.z - troupe->cornerZ) * troupe->rowsPerUnit), 0, troupe->rows - 1);
    int column = Clamp((int)((g_cam_worldMat.pos.x - troupe->cornerX) * troupe->columnsPerUnit), 0,
                       troupe->columns - 1);
    int cell = row * troupe->columns + column;

    if (troupe->cell != cell) {
        MobyType *type = troupe->type;
        CrateSlot *slot = troupe->slots;
        CrateSlot *lastSlot = slot + type->numSlots;
        Moby *mobys = type->mobys;
        CrateSlot *slots;
        unsigned short *starts;
        unsigned char *crate;
        unsigned char *lastCrate;
        unsigned int color;

        for (; slot != lastSlot; slot++) {
            CrateInstance *instance = slot->instances;
            CrateInstance *lastInstance = instance + slot->count;

            for (; instance != lastInstance; instance++) {
                Moby *moby = &mobys[instance->color.bytes.crate];

                moby->instance = 0;
            }
            slot->count = 0;
        }
        starts = &troupe->cellStarts[cell];
        color = troupe->color;
        slots = troupe->slots;
        crate = troupe->cellCrates + starts[0];
        lastCrate = troupe->cellCrates + starts[1];
        for (; crate != lastCrate; crate++) {
            int index = *crate;
            Moby *moby = &mobys[index];

            /* A crate that is there, does not move and takes part in collisions. */
            if ((((moby->flags & 0x2F) ^ 1) | (moby->bits & 0x18)) == 0) {
                CrateSlot *own = &slots[moby->form];
                CrateInstance *instance = &own->instances[own->count];

                own->count++;
                instance->color.word = (instance->color.word & 0xFF000000) | (color & 0xFFFFFF);
                instance->color.bytes.crate = index;
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&instance->center, &moby->matrix, &own->center);
                moby->instance = instance;
            }
        }
        troupe->cell = cell;
    }
}

/* Builds the lists, then walks over the slots without doing anything with them;
 * the retail code also holds this empty loop. */
static void func_L01_1196C8(CrateShared_Troupe *troupe)
{
    CrateSlot *slot;
    CrateSlot *lastSlot;

    func_L01_1194C0(troupe);
    slot = troupe->slots;
    lastSlot = slot + troupe->type->numSlots;
    for (; slot != lastSlot; slot++)
        ;
}
