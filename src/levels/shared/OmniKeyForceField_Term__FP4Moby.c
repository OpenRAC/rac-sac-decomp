/* OmniKeyForceField_Term__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the force field out of the collision grid, stops its sound and deletes the shared model
 * instance of the field.
 */

typedef unsigned int u32;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x17];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    char pad_4C[8];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
} Moby;

/* A fixed object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;                    /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    const Moby *owner;                      /* 0x04 */
} WorldGridIntersectResult;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int entry);

static __inline__ void RemoveStatic(WorldGrid *grid, unsigned short *entry)
{
    if (*entry != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *entry);
        *entry = 0xFFFF;
    }
}

typedef struct ObjVtbl {
    char pad_00[0x10];
    short delta;                            /* 0x10 */
    short index;
    void (*release)(void *self);            /* 0x14 */
} ObjVtbl;

typedef struct FieldObj {
    char pad_00[0xC];
    const ObjVtbl *vtbl;                    /* 0x0C */
} FieldObj;

typedef struct ForceFieldState {
    WorldGridIntersectResult link;          /* 0x00 */
    char pad_08[0x5C];
    u32 sound;                              /* 0x64 */
} ForceFieldState;

extern FieldObj *D_L04_0028AAC4;
extern int SOUND_IsHandleValid__FUi(u32 handle);
extern void SOUND_StopPositionalSound__FUib(u32 handle, int stop_flag);

static __inline__ void Release(FieldObj *obj)
{
    obj->vtbl->release((char *)obj + obj->vtbl->delta);
}

void OmniKeyForceField_Term__FP4Moby(Moby *self)
{
    ForceFieldState *state = self->state;

    RemoveStatic(&G_dynaGrid[state->link.grid], &state->link.cell);
    if (SOUND_IsHandleValid__FUi(state->sound))
        SOUND_StopPositionalSound__FUib(state->sound, 1);
    if (D_L04_0028AAC4 != 0) {
        Release(D_L04_0028AAC4);
        D_L04_0028AAC4 = 0;
    }
}
