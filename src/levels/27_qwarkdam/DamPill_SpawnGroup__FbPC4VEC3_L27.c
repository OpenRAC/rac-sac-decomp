/* DamPill_SpawnGroup__FbPC4VEC3 -- 612 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one pill enemy in front of the given position when the pill
 * controller has room for it, sets up its navigation, and sends it to a
 * leak if there is one or into a chase otherwise.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    unsigned char variant;      /* 0x47 */
    char pad_48[0x10];
    void *state;                /* 0x58 */
} Moby;

typedef struct EnemySlot {
    Moby *enemy;                /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;       /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct Navigate {
    char pad_00[0x10];
    void *restrictArea;         /* 0x10 */
    char pad_14[4];
    void *avoids;               /* 0x18 */
    char pad_1C[0x15];
    unsigned char avoidCount;   /* 0x31 */
    char pad_32[2];
} Navigate;

typedef struct NavMeshUserData {
    int field_00;
} NavMeshUserData;

typedef struct DamPillState {
    Navigate navigate;          /* 0x00 */
    NavMeshUserData navData;    /* 0x34 */
    Moby *controller;           /* 0x38 */
    Moby *leak;                 /* 0x3C */
    int field_40;
    unsigned int slot;          /* 0x44 */
    unsigned char fromPlane;    /* 0x48 */
} DamPillState;

extern const MATRIX4 g_identityMatrix;
extern struct MobyType *D_L27_0020BA38;

extern void *memset(void *dst, int value, u32 size);
extern Moby *DamPill_SearchForLeaks__Fv(void);
extern Moby *DamController_GetPillController__Fv(void);
extern void *DamController_GetSpongeAvoids__Fv(void);
extern void *DamController_GetSpongeRestrict__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
                                                           const MATRIX4 *mtx, unsigned int flags, void *data);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type,
                                                                       void *data);
extern void DamPill_GoToLeak__FP4MobyT0(Moby *moby, Moby *leak);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius,
                                                      float height);
extern void EnemyController_StartChase__FP4MobyUi(Moby *controller, unsigned int slot);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

static __inline__ u32 CountEnemies(Moby *controller)
{
    EnemySlot *slots = (EnemySlot *)controller->state;
    u32 count = 0;
    u32 i;

    for (i = 0; i < 12; i++) {
        if (slots[i].enemy != 0) {
            count++;
        }
    }
    return count;
}

static __inline__ EnemySlot *GetSlot(Moby *controller, unsigned int slot)
{
    return (EnemySlot *)controller->state + slot;
}

static __inline__ void AddScaledXZ(VEC4 *out, const VEC3 *base, const VEC4 *dir, float dist)
{
    out->x = base->x + dir->x * dist;
    out->z = base->z + dir->z * dist;
}

void DamPill_SpawnGroup__FbPC4VEC3(int fromPlane, const VEC3 *pos)
{
    MATRIX4 mtx;
    Moby *leak;
    Moby *pill;
    DamPillState *state;

    CopyMatrix(&mtx, &g_identityMatrix);
    leak = DamPill_SearchForLeaks__Fv();

    if (CountEnemies(DamController_GetPillController__Fv()) + 1 < 12) {
        AddScaledXZ(&mtx.pos, pos, &mtx.forward, 1.5f);
        mtx.pos.y = 5.0f;
        pill = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020BA38, fromPlane ? 0xDEAF7F7A : 0x432256F2, &mtx,
                                                             0xFF, 0);
        if (pill != 0) {
            state = (DamPillState *)pill->state;
            memset(&state->navigate, 0, sizeof(Navigate));
            state->navigate.avoidCount = 3;
            state->navigate.avoids = DamController_GetSpongeAvoids__Fv();
            state->navigate.restrictArea = DamController_GetSpongeRestrict__Fv();
            state->controller = DamController_GetPillController__Fv();
            state->leak = leak;
            state->slot = 0xFF;
            state->fromPlane = fromPlane;
            NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&state->navData, &pill->matrix.pos);
            Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(&state->navigate, pill, 1, &state->navData);

            if (fromPlane) {
                pill->variant = 0;
            } else {
                pill->variant = 1;
            }

            if (leak != 0) {
                DamPill_GoToLeak__FP4MobyT0(pill, leak);
            } else {
                state->slot = EnemyController_Add__FP4MobyT0P8Navigateff(state->controller, pill, &state->navigate,
                                                                         0.25f, 0.25f);
                EnemyController_StartChase__FP4MobyUi(state->controller, state->slot);
                GetSlot(state->controller, state->slot)->flags |= 0x10;
                pill->mode = 0;
            }
        }
    }
}
