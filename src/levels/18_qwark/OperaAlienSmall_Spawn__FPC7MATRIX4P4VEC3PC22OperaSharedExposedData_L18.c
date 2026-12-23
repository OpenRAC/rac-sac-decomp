/* OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a small opera alien from the data of its parent, launches it towards the
 * target and splashes goo where it appears.
 */

struct MATRIX4;
struct MobyType;
struct GooSplashConfig;
struct OperaAlienSmallLaunch;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct OperaSharedParams {
    int unk_00[13];                 /* 0x00 */
} OperaSharedParams;

typedef struct OperaSharedExposedData {
    const OperaSharedParams *params; /* 0x00 */
    int unk_04;                     /* 0x04 */
} OperaSharedExposedData;

typedef struct OperaAlienSmallParams {
    OperaSharedParams shared;       /* 0x00 */
    int unk_34;                     /* 0x34 */
    int unk_38;                     /* 0x38 */
    int unk_3C;                     /* 0x3C */
    char pad_40[0x10];
} OperaAlienSmallParams;

typedef struct OperaAlienSmallLaunch {
    int unk_00;                     /* 0x00 */
} OperaAlienSmallLaunch;

typedef struct OperaAlienSmallState {
    char pad_00[0xB8];
    OperaAlienSmallLaunch launch;   /* 0xB8 */
} OperaAlienSmallState;

typedef struct Moby {
    char pad_00[0x58];
    OperaAlienSmallState *state;    /* 0x58 */
} Moby;

extern const struct MobyType *D_L18_00214104;
extern const struct GooSplashConfig D_L18_0024C8A0;
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid, const struct MATRIX4 *mtx, unsigned int flags, void *data);
extern void Activate__21OperaAlienSmallLaunchP4VEC3(OperaAlienSmallLaunch *self, VEC3 *target);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const struct GooSplashConfig *config);

void OperaAlienSmall_Spawn__FPC7MATRIX4P4VEC3PC22OperaSharedExposedData(const struct MATRIX4 *matrix, VEC3 *target, const OperaSharedExposedData *shared)
{
    OperaAlienSmallParams params;
    Moby *moby;

    params.shared = *shared->params;
    params.unk_34 = shared->unk_04;
    params.unk_38 = 0;
    params.unk_3C = 0;
    moby = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L18_00214104, 0x11D1FBA9, matrix, 1, &params);
    if (moby) {
        Activate__21OperaAlienSmallLaunchP4VEC3(&moby->state->launch, target);
        GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, &D_L18_0024C8A0);
    }
}
