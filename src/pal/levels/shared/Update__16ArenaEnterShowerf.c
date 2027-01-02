/* Update__16ArenaEnterShowerf -- 1120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs an enemy's entrance into the shower arena: out of a wave tube, falling
 * from a swarm tube or rising out of a drain, depending on its type.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyFuncs {
    char pad_00[0x28];
    void (*update)(struct Moby *moby);  /* 0x28 */
} MobyFuncs;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
    char pad_08[8];
    MobyFuncs *funcs;           /* 0x10 */
    char pad_14[0x1C];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
} Moby;

typedef struct EnterData {
    unsigned char step;         /* 0x00 */
    unsigned char done;         /* 0x01 */
    float timer;                /* 0x04 */
    float fallSpeed;            /* 0x08 */
} EnterData;

typedef struct AnimData {
    char pad_00[0x18];
    float speed;                /* 0x18 */
} AnimData;

typedef struct ArenaBehavior {
    char pad_00[0xC];
    EnterData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
    char pad_14[0x14];
    char mover[4];              /* 0x28 */
} ArenaBehavior;

typedef struct ArenaEnter {
    int unk_00;
    ArenaBehavior *behavior;    /* 0x04 */
    char pad_08[8];
    AnimData **anims;           /* 0x10 */
    char pad_14[0xC];
    Moby *entrance;             /* 0x20 */
    Moby *door;                 /* 0x24 */
} ArenaEnter;

typedef struct CollSurfaceInfo {
    VEC3 normal;                /* 0x00 */
    int unk_0C;
    Moby *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaEnter *self, const AnimData *anim, int restart, int loop, float time);
extern void Update__13ArenaBehaviorf(ArenaEnter *self, float elapsed);
extern int rand(void);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
    float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category,
    int mask, Moby *filter);
extern void Arena4Drain_Open__FP4Moby(Moby *drain);
extern void Arena4Drain_Close__FP4Moby(Moby *drain);
extern void Arena4WaveTube_OpenDoor__FP4Moby(Moby *tube);
extern int Arena4WaveTube_IsOpen__FP4Moby(Moby *tube);
extern void Arena4WaveTube_CloseDoor__FP4Moby(Moby *tube);
extern void Arena4SwarmTube_UnUse__FP4Moby(Moby *tube);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ void AddScaled(VEC3 *dst, const VEC3 *dir, float scale)
{
    dst->x += dir->x * scale;
    dst->y += dir->y * scale;
    dst->z += dir->z * scale;
}

static __inline__ float RandRange(float min, float range)
{
    return (float)rand() * (1.0f / 2147483648.0f) * range + min;
}

void Update__16ArenaEnterShowerf(ArenaEnter *self, float elapsed)
{
    EnterData *data = self->behavior->data;
    Moby *moby = self->behavior->moby;

    switch (data->step) {
    case 0:
        CopyMatrix(&moby->matrix, &self->entrance->matrix);
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[0], 0, 1, 0.0f);
        data->timer = RandRange(0.0f, 1.5f);
        if (moby->type->id == 0xE58DCD01 || moby->type->id == 0xF1B2B8B2) {
            if (moby->type->forms[moby->form].id == 0xEBDE9250) {
                data->step = 5;
                moby->matrix.row[3].y -= 5.0f;
                Arena4Drain_Open__FP4Moby(self->entrance);
            } else {
                data->step = 4;
            }
        } else {
            data->step = 1;
        }
        break;
    case 1:
        data->timer -= elapsed;
        if (data->timer <= 0.0f) {
            data->timer = 0.0f;
            Arena4WaveTube_OpenDoor__FP4Moby(self->entrance);
            data->step = 2;
        }
        break;
    case 2:
        if (Arena4WaveTube_IsOpen__FP4Moby(self->entrance)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[1], 0, 1, 0.0f);
            data->step = 3;
        }
        break;
    case 3:
        AddScaled((VEC3 *)&moby->matrix.row[3], (VEC3 *)&moby->matrix.row[2], self->anims[4]->speed);
        data->timer += self->anims[4]->speed;
        if (data->timer >= 2.5f) {
            Arena4WaveTube_CloseDoor__FP4Moby(self->entrance);
            data->done = 1;
        }
        break;
    case 4: {
        CollSurfaceInfo surface;
        float distance;

        data->fallSpeed += 0.03f;
        if (data->fallSpeed > 0.4f)
            data->fallSpeed = 0.4f;
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(
                &distance, &surface, (VEC3 *)&moby->matrix.row[3], data->fallSpeed, 0x838, 0, moby)) {
            AddScaled((VEC3 *)&moby->matrix.row[3], &G_UpVector, -distance);
            data->done = 1;
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[3], 0, 1, 0.0f);
            Arena4SwarmTube_UnUse__FP4Moby(self->entrance);
        } else {
            AddScaled((VEC3 *)&moby->matrix.row[3], &G_UpVector, -data->fallSpeed);
        }
        break;
    }
    case 5:
        if (moby->matrix.row[3].y < 0.0f) {
            moby->matrix.row[3].y += 1.0f / 25.0f;
        } else {
            data->done = 1;
            Arena4Drain_Close__FP4Moby(self->entrance);
        }
        break;
    }
    Update__13ArenaBehaviorf(self, elapsed);
}
