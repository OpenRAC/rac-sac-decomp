/* DamSponge_Spawn__FP4VEC4P4Moby -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a sponge of a random form at the given place, sets up its navigation,
 * enters it in the target controller, shrinks it and plays its sound.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int uid;               /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct Navigate {
    char pad_00[0x10];
    void *restrictArea;             /* 0x10 */
    char pad_14[4];
    void *avoids;                   /* 0x18 */
    char pad_1C[0x18];
} Navigate;

typedef struct NavMeshUserData {
    int field_00;
} NavMeshUserData;

typedef struct DamSpongeState {
    char pad_00[0x18];
    Navigate navigate;              /* 0x18 */
    NavMeshUserData navData;        /* 0x4C */
    struct Moby *controller;        /* 0x50 */
    struct Moby *target;            /* 0x54 */
    struct Moby *owner;             /* 0x58 */
    float scale;                    /* 0x5C */
    float unk_60;                   /* 0x60 */
} DamSpongeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DamSpongeState *state;          /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

extern const MATRIX4 g_identityMatrix;
typedef struct DamSpongeGlobals {
    MobyType *type;                 /* 0x00 */
} DamSpongeGlobals;

extern DamSpongeGlobals D_L27_0020BAA8;
extern const char D_L27_00242A80[];
extern SoundHandle D_L27_00341040;

extern int rand(void);
extern void *memset(void *dst, int value, u32 size);
extern void *DamController_GetSpongeAvoids__Fv(void);
extern void *DamController_GetSpongeRestrict__Fv(void);
extern Moby *DamController_GetSpongeController__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const MobyType *type, unsigned int uid,
    const MATRIX4 *mtx, unsigned int flags, void *data);
extern void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(Navigate *navigate, Moby *moby, int type,
    void *data);
extern int TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(Moby *controller, Moby *enemy,
    const void *handlers);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h,
    const VEC4 *pos, float volume, float pitch, int a, float b, float c, float d);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->up.x = src->up.x;
    dst->up.y = src->up.y;
    dst->up.z = src->up.z;
    dst->up.w = src->up.w;
    dst->right.x = src->right.x;
    dst->right.y = src->right.y;
    dst->right.z = src->right.z;
    dst->right.w = src->right.w;
    dst->forward.x = src->forward.x;
    dst->forward.y = src->forward.y;
    dst->forward.z = src->forward.z;
    dst->forward.w = src->forward.w;
    dst->pos.x = src->pos.x;
    dst->pos.y = src->pos.y;
    dst->pos.z = src->pos.z;
    dst->pos.w = src->pos.w;
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void SetupNavigation(Navigate *navigate, Moby *moby, NavMeshUserData *data)
{
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(data, &moby->matrix.pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(navigate, moby, 1, data);
}

Moby *DamSponge_Spawn__FP4VEC4P4Moby(VEC4 *pos, Moby *owner)
{
    MATRIX4 mtx;
    Moby *moby;
    int form;

    CopyMatrix(&mtx, &g_identityMatrix);
    mtx.pos.x = pos->x;
    mtx.pos.z = pos->z;
    mtx.pos.y = 5.0f;
    form = RandomIndex(D_L27_0020BAA8.type->numForms);
    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020BAA8.type,
        D_L27_0020BAA8.type->forms[form].uid, &mtx, 0xFF, 0);
    if (moby == 0) {
        return 0;
    } else {
        DamSpongeState *state = moby->state;
        Navigate *navigate = &state->navigate;

        memset(navigate, 0, sizeof(Navigate));
        navigate->avoids = DamController_GetSpongeAvoids__Fv();
        navigate->restrictArea = DamController_GetSpongeRestrict__Fv();
        state->controller = DamController_GetSpongeController__Fv();
        SetupNavigation(navigate, moby, &state->navData);
        TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(state->controller, moby, D_L27_00242A80);
        state->owner = owner;
        state->target = 0;
        moby->mode = 0;
        moby->timer = 0.0f;
        Scale(&moby->matrix.right, 0.25f);
        Scale(&moby->matrix.forward, 0.25f);
        Scale(&moby->matrix.up, 0.25f);
        state->scale = 0.25f;
        state->unk_60 = 15.0f;
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L27_00341040, &moby->matrix.pos,
            1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        return moby;
    }
}
