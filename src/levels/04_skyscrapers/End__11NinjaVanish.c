/* End__11NinjaVanish -- 1000 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the vanishing of a ninja: puts it at a random place in front of the camera near its target,
 * inside its area and on its navigation mesh, turns it to the target, breaks the things around it
 * and refreshes what depends on its place.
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

extern float sqrtf(float x);

static __inline__ void Cross3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

typedef struct Navigate {
    char pad_00[0x4C];
    const struct Trigger *area;             /* 0x4C */
} Navigate;

typedef struct EnemyContent {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} EnemyContent;

typedef struct NinjaVanish {
    int f0;                                 /* 0x00 */
    EnemyContent *owner;                    /* 0x04 */
} NinjaVanish;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 G_UpVector;
extern int rand(void);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const struct Trigger *trigger, VEC3 *point);

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved,
    unsigned int flags);

extern void GU_DamageBreakables__FfPC4VEC3Ui(float radius, const VEC3 *pos, unsigned int type);
extern void RobotNinja_Moved__FP4Moby(Moby *moby);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return RandomFloat() * range + min;
}

static __inline__ void Normalize3(VEC3 *v)
{
    float lengthSq = LengthSq3(v);

    if (lengthSq < 9.5367431640625e-07f)
        return;
{ float inverse = 1.0f / sqrtf(lengthSq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;}
}

static __inline__ void CopyFlat(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void SubFlat(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void ScaleFlat(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->z = s * v->z;
}

static __inline__ void NormalizeFlat(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    ScaleFlat(v, v, scale);
}

/* Makes the side and up axes of a matrix fit its forward axis. */
static __inline__ void SetUpright(MATRIX4 *m, const VEC3 *up)
{
    Cross3((VEC3 *)&m->left, up, (const VEC3 *)&m->forward);
    m->left.w = 0.0f;
    Normalize3((VEC3 *)&m->left);
    Cross3((VEC3 *)&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->left);
}

void End__11NinjaVanish(NinjaVanish *self)
{
    Moby *moby = self->owner->moby;
    const Navigate *navigate = moby->params;
    const MATRIX4 *camera = GetCameraMatrix();
    VEC4 pos = {0.0f, moby->matrix.pos.y};
    const VEC3 *target;
    float distance;

    distance = RandomRange(3.0f, 8.0f);
    target = ENEMYTARGET_GetTargetPos__FUi(0);
    pos.x = target->x + camera->forward.x * distance;
    pos.z = target->z + camera->forward.z * distance;
    distance = RandomRange(-3.0f, 3.0f);
    pos.x += camera->left.x * distance;
    pos.z += camera->left.z * distance;
    if (navigate->area)
        TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(navigate->area, (VEC3 *)&pos);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &pos, 0, 0);
    CopyFlat((VEC3 *)&moby->matrix.pos, (const VEC3 *)&pos);
    SubFlat((VEC3 *)&moby->matrix.forward, ENEMYTARGET_GetTargetPos__FUi(0), (const VEC3 *)&moby->matrix.pos);
    NormalizeFlat((VEC3 *)&moby->matrix.forward);
    SetUpright(&moby->matrix, &G_UpVector);
    moby->matrix.left.w = 0.0f;
    moby->matrix.up.w = 0.0f;
    moby->matrix.forward.w = 0.0f;
    moby->matrix.pos.w = 1.0f;
    GU_DamageBreakables__FfPC4VEC3Ui(5.0f, (const VEC3 *)&moby->matrix.pos, 0);
    RobotNinja_Moved__FP4Moby(moby);
}
