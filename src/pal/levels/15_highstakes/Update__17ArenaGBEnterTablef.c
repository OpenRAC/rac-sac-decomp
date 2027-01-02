/* Update__17ArenaGBEnterTablef -- 1432 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Brings an enemy into the arena from a table: puts it on the table, lets it jump
 * from point to point along the table's path, then hands it over to its controller.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct JumpPath {
    int unk_00; /* 0x00 */
    VEC4 *points; /* 0x04 */
    char pad_08[0xC];
    unsigned short count; /* 0x14 */
} JumpPath;

typedef struct TableParams {
    JumpPath *path; /* 0x00 */
} TableParams;

typedef struct SpawnSlot {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} SpawnSlot;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    TableParams *params; /* 0x54 */
    SpawnSlot *slots; /* 0x58 */
    char pad_5C[0x8];
    int flags; /* 0x64 */
} Moby;

typedef struct MU_ParabolaConfig {
    float duration; /* 0x00 */
    char pad_04[0x30];
} MU_ParabolaConfig;

typedef struct EnterTableData {
    unsigned int step; /* 0x00 */
    float time; /* 0x04 */
    char pad_08[0xC];
    unsigned char pointIndex; /* 0x14 */
    MU_ParabolaConfig jump; /* 0x18 */
} EnterTableData;

typedef struct ActorContext {
    char pad_00[0xC];
    EnterTableData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} ActorContext;

typedef struct EnterTableAnims {
    int unk_00; /* 0x00 */
    unsigned int idle; /* 0x04 */
} EnterTableAnims;

typedef struct ArenaGBEnterTable {
    int unk_00; /* 0x00 */
    ActorContext *context; /* 0x04 */
    int unk_08; /* 0x08 */
    EnterTableAnims *anims; /* 0x0C */
    void *navigate; /* 0x10 */
    Moby *controller; /* 0x14 */
    unsigned int slot; /* 0x18 */
    Moby *table; /* 0x1C */
    char pad_20[0x8];
    unsigned char done; /* 0x28 */
} ArenaGBEnterTable;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(MU_ParabolaConfig *config, const VEC4 *from,
                                                                         const VEC3 *to, float time, float gravity);
extern const VEC3 *MU_Parabola__FP17MU_ParabolaConfigf(MU_ParabolaConfig *config, float time);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(void *navigate, VEC4 *pos, unsigned char *moved,
                                                          unsigned int flags);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inv * v->x;
    v->y = inv * v->y;
    v->z = inv * v->z;
}

/* Leaves a vector too short to have a direction as it is. */
static __inline__ void NormalizeSafe(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Rebuilds the side and up axes of a matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, (const VEC3 *)&m->forward);
    m->right.w = 0.0f;
    NormalizeSafe(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, (const VEC3 *)&m->right);
    m->up.w = 0.0f;
}

static __inline__ SpawnSlot *GetSlot(const Moby *controller, unsigned int index)
{
    return &controller->slots[index];
}

void Update__17ArenaGBEnterTablef(ArenaGBEnterTable *self, float deltaTime)
{
    EnterTableData *data = self->context->data;
    Moby *moby = self->context->moby;
    JumpPath *path;

    data->time += deltaTime;
    path = self->table->params->path;
    switch (data->step) {
    case 0:
        CopyMatrix(&moby->matrix, &self->table->matrix);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 0.2f, 0, 1);
        data->step = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->anims->idle, 0.125f, 0, 1, 0.0f);
        break;

    case 1:
        data->pointIndex++;
        if (data->pointIndex >= path->count) {
            data->step = 4;
        } else {
            VEC3 target;

            Set3(&target, path->points[data->pointIndex].x, path->points[data->pointIndex].y,
                 path->points[data->pointIndex].z);
            MU_Parabola_PrepareConfig_t__FP17MU_ParabolaConfigPC4VEC3T1ff(&data->jump, &moby->matrix.pos, &target,
                                                                         25.0f * (1.0f / 25.0f), -9.8f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
            data->time = 0.0f;
            data->step = 2;
        }
        break;

    case 2: {
        VEC3 pos;

        Copy3(&pos, (const VEC3 *)&moby->matrix.pos);
        Copy3((VEC3 *)&moby->matrix.pos, MU_Parabola__FP17MU_ParabolaConfigf(&data->jump, data->time));
        Subtract((VEC3 *)&moby->matrix.forward, (const VEC3 *)&moby->matrix.pos, &pos);
        moby->matrix.forward.y = 0.0f;
        Normalize(&moby->matrix.forward);
        Copy3(&pos, (const VEC3 *)&moby->matrix.pos);
        BuildBasis(&moby->matrix, &G_UpVector);
        Copy3((VEC3 *)&moby->matrix.pos, &pos);
        if (data->time > data->jump.duration) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
            data->step = 3;
        }
        break;
    }

    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->anims->idle, 0.125f, 0, 1, 0.0f);
            data->step = 1;
        }
        break;

    case 4: {
        VEC4 *pos = &moby->matrix.pos;

        self->done = 1;
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, pos, 0, 4);
        GU_ClampToFloor__FP4VEC3fPfb(pos, 1.0f, 0, 1);
        GetSlot(self->controller, self->slot)->flags &= ~0x10;
        GetSlot(self->controller, self->slot)->flags &= ~0x4;
        self->context->moby->flags &= ~0x400;
        self->table->mode = 0;
        break;
    }
    }
}
