/* ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig -- 628 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the vehicle up on its moby: motion state, continue point, entry in the dynamic
 * world grid, camera direction, controller context and the help messages.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x10];
    unsigned int field_78_0 : 16;   /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0xC];
    float floorHeight;              /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

typedef struct ClankVehicleConfig {
    char pad_00[0x7C];
    float field_7C;                 /* 0x7C */
} ClankVehicleConfig;

typedef struct Vehicle {
    char pad_00[0x2C];
    float speed;                    /* 0x2C */
    char pad_30[4];
    VEC3 velocity;                  /* 0x34 */
    char pad_40[0x20];
    int unk_60;                     /* 0x60 */
    int unk_64;                     /* 0x64 */
    float unk_68;                   /* 0x68 */
    int unk_6C;                     /* 0x6C */
    int unk_70;                     /* 0x70 */
    unsigned int flag_0 : 1;        /* 0x74 */
    unsigned int flag_1 : 1;
    unsigned int flag_2 : 1;
    unsigned int flag_3 : 1;
    unsigned int flag_4 : 1;
    unsigned int flag_5 : 1;
    unsigned int flag_6 : 1;
    unsigned int flags_7 : 25;
    char pad_78[0xC];
    int unk_84;                     /* 0x84 */
    char predictor[0x4C];           /* 0x88 */
    WorldGridTransientLink link;    /* 0xD4 */
    const ClankVehicleConfig *config;   /* 0xEC */
} Vehicle;

extern WorldGrid G_dynaGrid[];
extern unsigned char g_moby_firstInit;

extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(void *m, unsigned int *a, unsigned char *c);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(VEC3 *d, int a,
                                                                             float f, int blend);
extern void Predictor_Reset__FP9PredictorPC7MATRIX4(void *predictor, const MATRIX4 *matrix);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if ((moby->flags >> 3) & 1)
        attributes |= 0x400;
    return attributes;
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner))
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
}

static __inline__ void ScaleVector(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

int ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig(Moby *self, const ClankVehicleConfig *config)
{
    Vehicle *vehicle = self->state;

    self->field_78_16 = 2;
    Vehicle_Init__FP7Vehicle(vehicle);
    vehicle->config = config;
    vehicle->flag_5 = 0;
    vehicle->flag_4 = 0;
    vehicle->flag_3 = 0;
    vehicle->unk_60 = 0;
    vehicle->unk_64 = 0;
    vehicle->unk_70 = 0;
    vehicle->speed = 40.0f * 0.44704f * (1.0f / 25.0f);
    ScaleVector(&vehicle->velocity, (VEC3 *)&self->matrix.row[2], vehicle->speed);
    vehicle->unk_68 = config->field_7C;
    vehicle->unk_6C = 0;
    vehicle->unk_84 = 0;
    vehicle->flag_0 = 0;
    vehicle->flag_1 = 0;
    vehicle->flag_2 = 0;
    vehicle->flag_6 = 0;
    LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(self, 0, 0);
    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    InitTransient(&vehicle->link, self);
    AddTransient(&vehicle->link, GetCollisionAttributes(self) | 0x40);
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(
        (VEC3 *)&self->matrix.row[2], 0, 1.0f, 3);
    Predictor_Reset__FP9PredictorPC7MATRIX4(vehicle->predictor, &self->matrix);
    CONTROLLER_SetActiveContext__FUi(4);
    if (g_moby_firstInit)
        HUDHELP_ForgetHelpWasShown__Fi(-0x196);
    HUDHELP_ForgetHelpWasShown__Fi(-0x198);
    return 1;
}
