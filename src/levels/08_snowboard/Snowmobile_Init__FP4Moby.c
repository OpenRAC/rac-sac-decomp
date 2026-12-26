/* Snowmobile_Init__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares an enemy snowmobile: none is used in the third kind of challenge or without its
 * configuration; otherwise it is placed on the snow, turned along the slope and given its trails,
 * its spray and its engine sound, and its starting place is kept.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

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
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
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
    void *object;                           /* 0x4C */
    char pad_50[4];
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
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

typedef struct SnowTrail { char pad_00[0x1C]; } SnowTrail;
typedef struct SnowTrailConfig { char pad_00[0x10]; } SnowTrailConfig;
typedef struct MATRIX4U { float m[16]; } MATRIX4U;

typedef struct Snowmobile {
    VEC3 up;                                /* 0x000 */
    char pad_00C[0x8C];
    SnowTrail trails[3];                    /* 0x098 */
    float spray[2];                         /* 0x0EC */
    int soundDelay;                         /* 0x0F4 */
    VEC3 lastPos;                           /* 0x0F8 */
    char engineSound[0x14];                 /* 0x104 */
    unsigned char wasOnGround;              /* 0x118 */
    MATRIX4U start;                         /* 0x11C */
} Snowmobile;

typedef struct SnowmobileParams {
    void *formation;                        /* 0x00 */
    void *section;                          /* 0x04 */
} SnowmobileParams;

extern const SnowTrailConfig D_L08_00224FA8[3];
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recursive);
extern void Vehicle_Init__FP7Vehicle(void *vehicle);
extern int Snowmobile_ClampToFloor__FP4VEC3fT0(VEC3 *pos, float height, VEC3 *normal);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look, const VEC3 *side);
extern void SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(SnowTrail *trail, const SnowTrailConfig *config);
extern void SnowSpray_Reset__FP9SnowSpray(void *spray);
extern void SoundCrossfader_Init__FP15SoundCrossfader(void *fader);

static __inline__ void SetVisible(Moby *moby, int visible)
{
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, visible, 0);
}

int Snowmobile_Init__FP4Moby(Moby *self)
{
    Snowmobile *state;
    SnowmobileParams *params;
    unsigned int i;

    if (VehicleChallengeController_GetCurrentChallenge__Fv() == 2) {
        SetVisible(self, 0);
        return -1;
    }
    SetVisible(self, 1);
    self->classFlags = (self->classFlags & 0xFFF0FFFF) | 0x20000;
    params = self->params;
    state = self->state;
    if (params->formation == 0)
        return 0;
    if (params->section == 0)
        return 0;
    Vehicle_Init__FP7Vehicle(state);
    state->wasOnGround = 1;
    self->flags |= 0x20;
    Snowmobile_ClampToFloor__FP4VEC3fT0(POS(self), 0.2f, &state->up);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(LEFT(self), FORWARD(self), &state->up, FORWARD(self), LEFT(self));
    Copy3(UP(self), &state->up);
    Copy3(&state->lastPos, POS(self));
    for (i = 0; i < 3; i++)
        SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(&state->trails[i], &D_L08_00224FA8[i]);
    SnowSpray_Reset__FP9SnowSpray(state->spray);
    SoundCrossfader_Init__FP15SoundCrossfader(state->engineSound);
    state->start = *(const MATRIX4U *)&self->matrix;
    return 1;
}
