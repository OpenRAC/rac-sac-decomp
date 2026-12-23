/* CollectionRing_Init__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises a collection ring. Outside the second kind of vehicle challenge the ring
 * is hidden and -1 is returned; otherwise it is shown and its flare is reset.
 */

typedef struct ApeObj ApeObj;

typedef struct FLARE_Cluster {
    int unk_00;                 /* 0x00 */
} FLARE_Cluster;

typedef struct FLARE_ClusterConfig {
    float baseSize;             /* 0x00 */
} FLARE_ClusterConfig;

typedef struct AttentionGetter_FlareConfig {
    char pad_00[0x08];          /* 0x00 */
    FLARE_ClusterConfig cluster; /* 0x08 */
    char pad_0C[0x94];          /* 0x0C */
} AttentionGetter_FlareConfig;

typedef struct CollectionRingState {
    int unk_00;                 /* 0x00 */
    FLARE_Cluster flare;        /* 0x04 */
} CollectionRingState;

typedef struct Moby {
    char pad_00[0x45];          /* 0x00 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x06];          /* 0x46 */
    ApeObj *object;             /* 0x4C */
    char pad_50[0x08];          /* 0x50 */
    CollectionRingState *state; /* 0x58 */
    char pad_5C[0x08];          /* 0x5C */
    unsigned int flags;         /* 0x64 */
} Moby;

extern AttentionGetter_FlareConfig g_AttentionGetter_flareConfig[];
extern int VehicleChallengeController_GetCurrentChallenge__Fv(void);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(FLARE_Cluster *cluster, const FLARE_ClusterConfig *config, int count);

static __inline__ void ResetFlare(FLARE_Cluster *cluster, int type)
{
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(cluster, &g_AttentionGetter_flareConfig[type].cluster, 2);
}

int CollectionRing_Init__FP4Moby(Moby *moby)
{
    CollectionRingState *state;

    if (VehicleChallengeController_GetCurrentChallenge__Fv() != 2) {
        if (moby->object != 0)
            SetVisible__6ApeObjbT1(moby->object, 0, 0);
        moby->flags |= 0x20;
        return -1;
    }
    if (moby->object != 0)
        SetVisible__6ApeObjbT1(moby->object, 1, 0);
    moby->flags &= ~0x20;
    state = moby->state;
    state->unk_00 = 0;
    ResetFlare(&state->flare, 2);
    moby->mode = 0;
    return 1;
}
