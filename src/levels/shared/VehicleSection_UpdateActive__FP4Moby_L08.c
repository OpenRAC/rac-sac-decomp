/* VehicleSection_UpdateActive__FP4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the current track section a step ahead of itself, sets its group and moves on to the next
 * section once the camera has passed its end; the section left behind stops being drawn when the
 * camera is well past it. The retail code also works out where the previous section is attached and
 * does not read it.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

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

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

typedef struct Tie {
    int f00;                                /* 0x00 */
    MATRIX4 matrix;                         /* 0x04 */
} Tie;

typedef struct SectionParams {
    Tie *tie;                               /* 0x00 */
    Moby *next;                             /* 0x04 */
    char pad_08[4];
    unsigned char group;                    /* 0x0C */
} SectionParams;

extern int G_levelId;
extern Moby *g_vsPCurrentSection;
extern Moby *D_L08_001F07F4;
extern unsigned char D_L08_001F0800;
extern void VehicleSection_RenderCallbackBackwards__F10DRAW_LayerPv(int layer, void *data);
extern void VehicleSection_RenderCallbackForwards__F10DRAW_LayerPv(int layer, void *data);
extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void VehicleSection_CheckSingleFileTriggers__FP4Moby(Moby *section);
extern void VehicleSection_Activate__FP4MobyT0(Moby *section, Moby *previous);
extern void VehicleSection_StopDrawing__FP4Moby(Moby *section);
extern const MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);

static __inline__ void AddRenderCallback(void)
{
    if (G_levelId == 17)
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(2, VehicleSection_RenderCallbackBackwards__F10DRAW_LayerPv, 0);
    else
        DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(2, VehicleSection_RenderCallbackForwards__F10DRAW_LayerPv, 0);
}

static __inline__ const VEC3 *GetStart(const SectionParams *params)
{
    return (const VEC3 *)&params->tie->matrix.up;
}

static __inline__ const VEC3 *GetEnd(const SectionParams *params)
{
    return (const VEC3 *)&params->tie->matrix.forward;
}

/* Way through a section, from its end to its start. */
static __inline__ void GetBackward(VEC3 *out, const SectionParams *params)
{
    Sub3(out, GetStart(params), GetEnd(params));
}

/* Point where the previous section is attached. */
static __inline__ void GetEntrance(VEC3 *out, const SectionParams *params)
{
    VEC3 length;

    GetBackward(&length, params);
    Add3(out, (const VEC3 *)&params->tie->matrix.pos, &length);
}

void VehicleSection_UpdateActive__FP4Moby(Moby *self)
{
    Moby *section = g_vsPCurrentSection;

    if (section != 0) {
        VEC3 end;
        SectionParams *params;
        const MATRIX4 *matrix;

        AddRenderCallback();
        GetEntrance(&end, section->params);
        params = section->params;
        LEVEL_OverrideGroup__FUcb(params->group, 1);
        if (VehicleChallengeController_GetCurrentChallenge__Fv() != 2)
            VehicleSection_CheckSingleFileTriggers__FP4Moby(section);
        matrix = &params->tie->matrix;
        if (matrix->pos.z + matrix->forward.z < self->matrix.pos.z && params->next != 0) {
            VehicleSection_Activate__FP4MobyT0(params->next, section);
            AddRenderCallback();
        } else if (D_L08_001F0800) {
            if (matrix->pos.z - matrix->forward.z < CAMDRIVER_GetWorldMatrix__Fv()->pos.z) {
                VehicleSection_StopDrawing__FP4Moby(D_L08_001F07F4);
                D_L08_001F0800 = 0;
            }
        }
    }
}
