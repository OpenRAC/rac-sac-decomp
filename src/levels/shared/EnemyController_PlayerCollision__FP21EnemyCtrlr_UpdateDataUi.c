/* EnemyController_PlayerCollision__FP21EnemyCtrlr_UpdateDataUi -- 1024 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes every enemy that moved out of a circle around the player, as far as
 * its navigation allows. The margin around the player depends on the first
 * person view and on the gadget in use. The two moved coordinates are copied
 * first and then overwritten, the centre of the enemy is stored after each of
 * its two offsets, and both branches repeat the code that checks and stores
 * the new position, as in the original code.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct CollisionSphere {
    int unk_00;
    VEC3 center;                    /* 0x04 */
    int unk_10;
    float radius;                   /* 0x14 */
} CollisionSphere;

typedef struct PrimList {
    int count;                      /* 0x00 */
    CollisionSphere *prims;         /* 0x04 */
} PrimList;

typedef struct MobyForm {
    char pad_00[0xC];
    PrimList *primList;             /* 0x0C */
    char pad_10[0x24];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct EnemyControllerEntry {
    Moby *moby;                     /* 0x00 */
    void *navigate;                 /* 0x04 */
    char pad_08[0x12];
    unsigned short flags;           /* 0x1A */
} EnemyControllerEntry;

typedef struct EnemyCtrlr_UpdateData {
    EnemyControllerEntry *entry;    /* 0x00 */
    VEC4 pos;                       /* 0x04 */
    char pad_14[0xC];
} EnemyCtrlr_UpdateData;

typedef struct GadgetState {
    char pad_00[0x44];
    int mode;                       /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x534];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

#define SCALED_ENEMY_ID 0xEF76F84F

extern PLAYER *g_pActivePlayer;
extern VEC3 G_AtVector;

extern float sqrtf(float x);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float LengthSq(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* The squared horizontal distance covered since the update started. */
static __inline__ float FlatMoveSq(const EnemyCtrlr_UpdateData *data, const VEC4 *pos)
{
    float x = data->pos.x - pos->x;
    float z = data->pos.z - pos->z;

    return x * x + z * z;
}

static __inline__ void AddFlat(VEC4 *pos, float x, float z, float amount)
{
    pos->x += x * amount;
    pos->z += z * amount;
}

static __inline__ void AddScaled(VEC4 *pos, const VEC3 *axis, float amount)
{
    pos->x += axis->x * amount;
    pos->z += axis->z * amount;
}

/* The horizontal position of base moved along an axis. */
static __inline__ void FlatPoint(VEC2 *out, const VEC4 *base, const VEC4 *axis, float amount)
{
    out->x = base->x + axis->x * amount;
    out->y = base->z + axis->z * amount;
}

static __inline__ void MovePoint(VEC2 *point, const VEC4 *axis, float amount)
{
    point->x += axis->x * amount;
    point->y += axis->z * amount;
}

static __inline__ float FlatOffset(VEC2 *out, const VEC2 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->z;
    return out->x * out->x + out->y * out->y;
}

static __inline__ int IsGadgetMode(const PLAYER *player, int mode)
{
    return player->gadgets->mode == mode;
}

void EnemyController_PlayerCollision__FP21EnemyCtrlr_UpdateDataUi(EnemyCtrlr_UpdateData *data, unsigned int count)
{
    float margin = 0.62f;
    unsigned int i;

    if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer)) {
        margin = 0.82f;
    } else if (IsGadgetMode(g_pActivePlayer, 1) || g_pActivePlayer->gadgets->mode == 4) {
        margin = 0.3f;
    } else if (g_pActivePlayer->gadgets->mode == 3) {
        margin = 2.0f;
    } else if (g_pActivePlayer->gadgets->mode == 2) {
        margin = 1.75f;
    }
    for (i = 0; i < count; i++) {
        EnemyControllerEntry *entry = data[i].entry;

        if (!(entry->flags & 0x10)) {
            Moby *moby = entry->moby;
            const VEC4 *pos = &moby->pos;

            if (FlatMoveSq(&data[i], pos) > 0.0001f) {
                PrimList *list = moby->type->forms[moby->form].primList;
                CollisionSphere *sphere = list->prims;
                VEC2 delta;
                VEC2 point;
                float square;
                float radius;

                FlatPoint(&point, pos, &moby->right, sphere->center.x);
                MovePoint(&point, &moby->forward, sphere->center.z);
                square = FlatOffset(&delta, &point, &g_pActivePlayer->pos);
                radius = list->prims->radius;
                if (moby->type->id == SCALED_ENEMY_ID)
                    radius *= sqrtf(LengthSq(&moby->forward));
                radius += margin;
                if (square < radius * radius) {
                    float dist = Sqrt(square);
                    float depth = radius - dist;
                    Moby *moved = entry->moby;
                    VEC4 *movedPos = &moved->pos;
                    VEC4 target;

                    if (dist > 0.00001f) {
                        float scale = depth / dist;

                        Copy(&target, movedPos);
                        AddFlat(&target, delta.x, delta.y, scale);
                        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(entry->navigate, &target, 0, 0)) {
                            Copy(movedPos, &target);
                            MOBY_Moved__FP4Moby(entry->moby);
                        }
                    } else {
                        Copy(&target, movedPos);
                        AddScaled(&target, &G_AtVector, depth);
                        if (Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(entry->navigate, &target, 0, 0)) {
                            Copy(movedPos, &target);
                            MOBY_Moved__FP4Moby(entry->moby);
                        }
                    }
                }
            }
        }
    }
}
