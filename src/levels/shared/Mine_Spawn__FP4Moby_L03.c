/* Mine_Spawn__FP4Moby -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a mine held by the launcher and starts the electric arcs to the
 * launcher's prongs and around the mine; if none is free, recycles an old one.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    int id[2];
} SoundHandle;

typedef struct {
    char unk_00[0x44];
} Electric_Config;

struct Moby;

typedef struct {
    struct Moby *launcher;  /* 0x00 */
    char pad_04[0x10];
    VEC3 pos;               /* 0x14 */
    char pad_20[0x20];
    unsigned int level;     /* 0x40 */
    int unk_44;             /* 0x44 */
    unsigned char hasOrdinanceMod;   /* 0x48 */
    unsigned char hasPersistenceMod; /* 0x49 */
    char pad_4A[2];
    void *prongArcs[3];     /* 0x4C */
    void *boltArcs[8];      /* 0x58 */
    VEC3 boltEnds[8];       /* 0x78 */
    char pad_D8[0x20];
    int unk_F8;             /* 0xF8 */
    int unk_FC;             /* 0xFC */
    char pad_100[0xD0];
    int sound;              /* 0x1D0 */
} MineState;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 forward;           /* 0x10 */
    VEC4 up;                /* 0x20 */
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x45 - 0x3C];
    unsigned char mode;     /* 0x45 */
    char pad_46[0x58 - 0x46];
    MineState *state;       /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0xC];
    void *oldest;           /* 0x0C */
} MineList;

typedef struct {
    char pad_00[0x5C];
    unsigned int level;     /* 0x5C */
} GadgetData;

extern const MATRIX4 g_identityMatrix;
extern Electric_Config D_L03_00295D88;
extern SoundHandle D_L03_003DA6A0[];
extern Electric_Config D_L03_003DD4D0[];
extern MineList *D_L03_00295BBC;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void Mine_UpdateMinePosition_Melee__FP4Moby(Moby *self);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void *Electric_GetPooledData__Fv(void);
extern void MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(Moby *launcher, int prong, VEC3 **location);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(void *data, const Electric_Config *config, const VEC3 *start, const VEC3 *end, const void *axis);
extern void Mine_UpdateMeshGroup__FP4MobyUi(Moby *self, unsigned int mode);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(void *moby, int now);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int GetBoltCount(MineState *state)
{
    unsigned int maxLevel = 3;

    return *Min(&state->level, &maxLevel) + 5;
}

Moby *Mine_Spawn__FP4Moby(Moby *launcher)
{
    Moby *mine = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x5F3D3E27, 0x5F3D3E27, &g_identityMatrix, 0);

    if (mine != 0) {
        MineState *state = mine->state;

        state->launcher = launcher;
        state->level = GADGET_GetData__FUi(9)->level;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(mine, &D_L03_003DA6A0[state->level], 1.0f, 1.0f, 1, 1.0f, 0, 0);
        CopyVec3(&state->pos, &state->launcher->pos);
        Mine_UpdateMinePosition_Melee__FP4Moby(mine);
        mine->mode = 2;
        state->unk_44 = 0;
        state->unk_F8 = 0;
        state->unk_FC = 0;
        state->hasOrdinanceMod = GADGET_IsModInstalled__FUiUi(9, 22);
        state->hasPersistenceMod = GADGET_IsModInstalled__FUiUi(9, 23);

        {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                state->prongArcs[i] = Electric_GetPooledData__Fv();
                if (state->prongArcs[i] != 0) {
                    VEC3 *prong;

                    MineLauncher_GetProngLocation__FP4MobyiPP4VEC3(launcher, i, &prong);
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(state->prongArcs[i], &D_L03_00295D88, &mine->pos, prong, &launcher->forward);
                }
            }
        }
        {
            unsigned int i;

            for (i = 0; i < GetBoltCount(state); i++) {
                CopyVec3(&state->boltEnds[i], &mine->pos);
                state->boltArcs[i] = Electric_GetPooledData__Fv();
                if (state->boltArcs[i] != 0) {
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(state->boltArcs[i], &D_L03_003DD4D0[state->level], &mine->pos, &state->boltEnds[i], &launcher->forward);
                }
            }
        }

        Mine_UpdateMeshGroup__FP4MobyUi(mine, mine->mode);
    } else {
        MOBY_DestroyMobyCompletely__FP4Mobyb(D_L03_00295BBC->oldest, 1);
        mine = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x5F3D3E27, 0x5F3D3E27, &g_identityMatrix, 0);
    }
    return mine;
}
