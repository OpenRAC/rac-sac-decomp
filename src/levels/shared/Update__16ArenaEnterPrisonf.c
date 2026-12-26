/* Update__16ArenaEnterPrisonf -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs an enemy's entrance through a prison cell: waits for the door and the
 * bridge, walks the enemy out and closes both behind it.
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
    char pad_00[4];
    unsigned char step;         /* 0x04 */
    unsigned char done;         /* 0x05 */
    float timer;                /* 0x08 */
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

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaEnter *self, const AnimData *anim, int restart, int loop, float time);
extern void Update__13ArenaBehaviorf(ArenaEnter *self, float elapsed);
extern int rand(void);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(Moby *moby, void *mover, Moby *parent);
extern void Arena_FindMoverMoby__FP4MobyP9MobyMover(Moby *moby, void *mover);
extern void Arena1CellDoor_Open__FP4Moby(Moby *door);
extern void Arena1CellDoor_Close__FP4Moby(Moby *door);
extern void Arena1CellBridge_Extend__FP4Moby(Moby *bridge);
extern void Arena1CellBridge_Retract__FP4Moby(Moby *bridge);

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

void Update__16ArenaEnterPrisonf(ArenaEnter *self, float elapsed)
{
    EnterData *data = self->behavior->data;
    void *mover = self->behavior->mover;
    Moby *moby = self->behavior->moby;
    Moby *door = self->door;

    switch (data->step) {
    case 0:
        CopyMatrix(&moby->matrix, &self->entrance->matrix);
        Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(moby, self->behavior->mover, self->entrance);
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[0], 0, 1, 0.0f);
        data->timer = RandRange(4.0f, 1.0f);
        data->step = 1;
        break;
    case 1:
        data->timer -= elapsed;
        if (data->timer <= 0.0f) {
            data->timer = 0.0f;
            Arena1CellDoor_Open__FP4Moby(door);
            data->step = 2;
        }
        break;
    case 2:
        if (door->mode == 2) {
            Arena1CellBridge_Extend__FP4Moby(self->entrance);
            data->step = 3;
        }
        break;
    case 3:
        if (self->entrance->mode == 2) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->anims[1], 0, 1, 0.0f);
            data->step = 5;
        }
        break;
    case 5:
        AddScaled((VEC3 *)&moby->matrix.row[3], (VEC3 *)&moby->matrix.row[2], self->anims[4]->speed);
        data->timer += self->anims[4]->speed;
        GU_ClampToFloor__FP4VEC3fPfb((VEC3 *)&moby->matrix.row[3], 0.2f, 0, 1);
        Arena_FindMoverMoby__FP4MobyP9MobyMover(moby, mover);
        if (data->timer >= 10.0f) {
            Arena1CellDoor_Close__FP4Moby(door);
            Arena1CellBridge_Retract__FP4Moby(self->entrance);
            data->done = 1;
        }
        break;
    }
    moby->type->funcs->update(moby);
    Update__13ArenaBehaviorf(self, elapsed);
}
