/* ClankPlr_Update__FP4Mobyf -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On its first update after a continue point was used, gives the player back the
 * holo disguise that was worn there.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;         /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;      /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[4];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x11];
    struct ContinuePointState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct ContinuePointState {
    Moby *enemy;                /* 0x00 */
} ContinuePointState;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct ClankPlayer {
    char pad_00[0x11E0];
    Moby *disguise;             /* 0x11E0 */
} ClankPlayer;

typedef struct MonocleEnemyInfo MonocleEnemyInfo;

extern unsigned char G_bLevelHasCP;
extern ClankPlayer *D_L01_0026B518;
extern PLAYER *g_pActivePlayer;
extern Moby *ContinuePoint_GetLastCP__Fv(void);
extern const MonocleEnemyInfo *HoloMonocle_GetEnemyInfo__FP4Moby(Moby *moby);
extern Moby *HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(const MonocleEnemyInfo *info, Moby *moby, int instant);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void ClankPlr_Update__FP4Mobyf(Moby *moby, float elapsed)
{
    if (moby->phase == 0) {
        if (G_bLevelHasCP) {
            Moby *point = ContinuePoint_GetLastCP__Fv();
            ContinuePointState *state;
            const MonocleEnemyInfo *info;

            if (point != 0 && (state = point->state)->enemy != 0
                && (info = HoloMonocle_GetEnemyInfo__FP4Moby(state->enemy)) != 0) {
                if (state->enemy->flags & 1) {
                    D_L01_0026B518->disguise = HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(info, state->enemy, 1);
                } else {
                    const MobyType *type = state->enemy->type;
                    unsigned int i;
                    float best = 1.0e30f;
                    Moby *nearest = 0;

                    for (i = 0; i < type->numMobys; i++) {
                        Moby *other = &type->mobys[i];

                        if ((other->flags & 1) && state->enemy->form == other->form) {
                            float distance = DistanceSquared(&g_pActivePlayer->pos, &other->pos);

                            if (distance < best) {
                                best = distance;
                                nearest = other;
                            }
                        }
                    }

                    if (nearest != 0)
                        D_L01_0026B518->disguise = HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(info, nearest, 1);
                    else
                        D_L01_0026B518->disguise = 0;
                }
            } else {
                D_L01_0026B518->disguise = 0;
            }
        }
        moby->phase = 1;
    }
}
