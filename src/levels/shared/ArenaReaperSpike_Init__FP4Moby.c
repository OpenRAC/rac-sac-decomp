/* ArenaReaperSpike_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the state of a spike and starts its two ribbon trails at the current
 * position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RibbonGroup {
    char pad_00[0x1C];
} RibbonGroup;

typedef struct ArenaReaperSpikeContent {
    int unk_00;
    const void *vtable; /* 0x04 */
    float angularSpeed; /* 0x08 */
    float angle;        /* 0x0C */
    char pad_10[0x4C];
    float time;   /* 0x5C */
    float floorY; /* 0x60 */
    float unk_64;
    RibbonGroup ribbonX; /* 0x68 */
    RibbonGroup ribbonY; /* 0x84 */
} ArenaReaperSpikeContent;

typedef struct Moby {
    VEC3 right; /* 0x00 */
    float pad_0C;
    VEC3 up; /* 0x10 */
    char pad_1C[0x14];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x1C];
    ArenaReaperSpikeContent *state; /* 0x58 */
} Moby;

extern const char _vt$23ArenaReaperSpikeContent[];
extern int g_aReaperSpike_ribbonSys[];
extern const int D_L03_002950D8[];

extern void RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(RibbonGroup *group, int system, const void *settings);
extern void ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RibbonGroup *group, const VEC3 *pos, const VEC3 *side);

static __inline__ void Construct(ArenaReaperSpikeContent *self)
{
    if (self != 0)
        self->vtable = _vt$23ArenaReaperSpikeContent;
}

static __inline__ void CreateRibbon(RibbonGroup *group)
{
    RIBBON_CreateLinearRibbonGroup__FP18RIBBON_LinearGroupiPC21RIBBON_LinearSettings(group, g_aReaperSpike_ribbonSys[0], D_L03_002950D8);
}

int ArenaReaperSpike_Init__FP4Moby(Moby *moby)
{
    ArenaReaperSpikeContent *content = moby->state;

    Construct(content);
    content->time = 0.0f;
    content->floorY = 0.0f;
    content->unk_64 = 0.0f;
    content->angularSpeed = 0.0f;
    content->angle = 0.0f;
    CreateRibbon(&content->ribbonX);
    ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&content->ribbonX, &moby->pos, &moby->right);
    CreateRibbon(&content->ribbonY);
    ArenaReaperSpike_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&content->ribbonY, &moby->pos, &moby->up);
    return 1;
}
