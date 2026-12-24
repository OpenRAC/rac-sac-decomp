/* MidgeSpawnController_SpawnNextFromQueue__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a free spawner, one on screen if possible and a random one otherwise, and creates the
 * next queued midge there.
 */

typedef unsigned int u32;
typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct SpawnParams {
    MobyLink spawners[8];           /* 0x00 */
    MobyLink alarms[8];             /* 0x20 */
    float interval;                 /* 0x40 */
    MobyLink midge;                 /* 0x44 */
} SpawnParams;

typedef struct SpawnState {
    unsigned int spawnerCount;      /* 0x00 */
    unsigned int alarmCount;        /* 0x04 */
    unsigned int queued;            /* 0x08 */
    char midgeParams[0x80];         /* 0x0C */
} SpawnState;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int uid;               /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0xC];
    int (*init)(Moby *moby);        /* 0x14 */
    char pad_18[0x20];
    u32 paramsSize;                 /* 0x38 */
} MobyType;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    SpawnState *state;              /* 0x58 */
};

extern int MidgeSpawner_Usable__FP4Moby(Moby *spawner);
extern void MidgeSpawner_Poof__FP4MobyT0(Moby *spawner, Moby *midge);
extern void StaticMidge_SetupAsClone__FP4Moby(Moby *midge);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int rand(void);
extern void *memcpy(void *dst, const void *src, u32 size);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid,
    const MATRIX4 *mtx, unsigned int flags, void *data);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ int InitFailed(const MobyType *type, Moby *moby)
{
    return type->init(moby) != 1;
}

static __inline__ void GetSpawnMatrix(MATRIX4 *out, const Moby *spawner)
{
    CopyMatrix(out, &spawner->matrix);
    GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&out->pos, 0.2f, 0, 1);
}

void MidgeSpawnController_SpawnNextFromQueue__FP4Moby(Moby *self)
{
    SpawnParams *params = self->params;
    SpawnState *state = self->state;
    Moby *usable[8];
    MATRIX4 matrix;
    Moby *spawner = 0;
    int usableCount = 0;
    MobyType *type;
    Moby *midge;
    unsigned int i;

    for (i = 0; i < state->spawnerCount; i++) {
        Moby *candidate = params->spawners[i].moby;

        if (MidgeSpawner_Usable__FP4Moby(candidate)) {
            usable[usableCount++] = candidate;
            if (GU_IsOnScreen__FPC4VEC3((VEC3 *)&candidate->matrix.pos)) {
                spawner = candidate;
                break;
            }
        }
    }
    if (spawner == 0) {
        if (usableCount == 0) {
            return;
        }
        spawner = usable[rand() % usableCount];
    }

    GetSpawnMatrix(&matrix, spawner);

    type = params->midge.moby->type;
    midge = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(type,
        type->forms[params->midge.moby->form].uid, &matrix, 0xFF, 0);
    if (midge != 0) {
        memcpy(midge->params, state->midgeParams, type->paramsSize);
        if (InitFailed(type, midge)) {
            MOBY_DestroyMoby__FP4MobybN21(midge, 0, 0, 1);
        } else {
            StaticMidge_SetupAsClone__FP4Moby(midge);
            MidgeSpawner_Poof__FP4MobyT0(spawner, midge);
            state->queued--;
        }
    }
}
