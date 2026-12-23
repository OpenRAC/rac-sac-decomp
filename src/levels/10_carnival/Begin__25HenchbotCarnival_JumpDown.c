/* Begin__25HenchbotCarnival_JumpDown -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the jump from the enemy's place to its landing point: finds a valid
 * spot on the floor, sets the top of the arc and starts the first substate.
 */

typedef struct VEC3 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                            /* 0x00 */
    float y;                            /* 0x04 */
    float z;                            /* 0x08 */
    float w;                            /* 0x0C */
} VEC4;


typedef struct JumpDownData {
    char pad_00[0x8];
    VEC3 start;                         /* 0x08 */
    VEC3 end;                           /* 0x14 */
    VEC3 middle;                        /* 0x20 */
    float time;                         /* 0x2C */
} JumpDownData;

typedef struct SpawnerData {
    char pad_00[0x188];
    int landedCount;                    /* 0x188 */
} SpawnerData;

struct CarnivalParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                           /* 0x30 */
    char pad_40[0x14];
    struct CarnivalParams *params;      /* 0x54 */
    void *state;                        /* 0x58 */
} Moby;

typedef struct CarnivalParams {
    char pad_00[0x3C];
    Moby *spawner;                      /* 0x3C */
    char pad_40[0x4];
    Moby *landing;                      /* 0x44 */
} CarnivalParams;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                         /* 0x0C */
    Moby *moby;                         /* 0x10 */
} StateMachine;

typedef struct JumpDown {
    int unk_00;                         /* 0x00 */
    StateMachine *machine;              /* 0x04 */
} JumpDown;

typedef struct NavigateParams {
    char pad_00[0x2C];
    float height;                       /* 0x2C */
} NavigateParams;

extern NavigateParams *HenchbotShared_GetChargeRunNavParams__Fv(void);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void ChangeSubstate__25HenchbotCarnival_JumpDownUi(JumpDown *self, unsigned int substate);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void Begin__25HenchbotCarnival_JumpDown(JumpDown *self)
{
    Moby *moby = self->machine->moby;
    JumpDownData *data = self->machine->data;
    CarnivalParams *params = moby->params;
    VEC4 landing;

    data->time = 0.0f;
    CopyVec3(&data->start, (const VEC3 *)&moby->pos);
    CopyVec4(&landing, &params->landing->pos);
    GU_ClampToFloor__FP4VEC3fPfb(&landing, HenchbotShared_GetChargeRunNavParams__Fv()->height, 0, 1);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &landing, 0, 0);
    CopyVec3(&data->end, (const VEC3 *)&landing);
    SetVec3(&data->middle, (data->start.x + data->end.x) * 0.5f, *Min(&data->start.y, &data->end.y),
            (data->start.z + data->end.z) * 0.5f);
    data->middle.y += 1.0f;
    ((SpawnerData *)params->spawner->state)->landedCount++;
    ChangeSubstate__25HenchbotCarnival_JumpDownUi(self, 0);
}
