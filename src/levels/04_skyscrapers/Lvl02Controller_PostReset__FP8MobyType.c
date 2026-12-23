/* Lvl02Controller_PostReset__FP8MobyType -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After a reset, removes the objects that do not belong to the current part of the
 * level: outside the challenges, during one, or after all of them.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[3];
    unsigned char group;            /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct ControllerParams {
    MobyLink players[5];            /* 0x00, one per challenge */
    MobyLink continuePoint;         /* 0x14 */
    MobyLink carSpawner;            /* 0x18 */
} ControllerParams;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
} MobyType;

typedef struct UberBOG {
    char pad_00[0x44];
    Moby *mobys;                    /* 0x44 */
    int numMobys;                   /* 0x48 */
} UberBOG;

struct PLAYER;

extern unsigned char g_moby_firstInit;
extern UberBOG *G_UberBOG;

extern Moby *GadgetBotController_GetInstance__Fv(void);
extern int GadgetBotController_GetActiveChallengeId__Fv(void);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern struct PLAYER *DummyPlayer_GetPlayerFromMoby__FP4Moby(Moby *moby);
extern void PLAYER_Activate__FP6PLAYER(struct PLAYER *player);
extern void FlyingCarSpawner_Disable__FP4Moby(Moby *moby);

void Lvl02Controller_PostReset__FP8MobyType(MobyType *type)
{
    ControllerParams *params = type->mobys->params;
    Moby *moby;
    Moby *end;

    if (g_moby_firstInit) {
        GadgetBotController_GetInstance__Fv()->flags |= 0x10;
    }
    if (GLOBAL_GetFlag__FUiUc(0xA9, 0xFF) == 0) {
        int challenge = GadgetBotController_GetActiveChallengeId__Fv();

        if (challenge == -1) {
            moby = G_UberBOG->mobys;
            end = moby + G_UberBOG->numMobys;
            for (; moby < end; moby++) {
                if (moby->group != 0) {
                    MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
                }
            }
        } else {
            if (params->players[challenge].moby == 0) {
                return;
            }
            moby = G_UberBOG->mobys;
            end = moby + G_UberBOG->numMobys;
            for (; moby < end; moby++) {
                if (moby->group == 20) {
                    MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
                }
            }
            PLAYER_Activate__FP6PLAYER(
                DummyPlayer_GetPlayerFromMoby__FP4Moby(params->players[challenge].moby));
        }
        FlyingCarSpawner_Disable__FP4Moby(params->carSpawner.moby);
    } else {
        moby = G_UberBOG->mobys;
        end = moby + G_UberBOG->numMobys;
        for (; moby < end; moby++) {
            if (moby->group != 0 && moby->group != 20) {
                MOBY_DestroyMoby__FP4MobybN21(moby, 0, 0, 0);
            }
        }
        MOBY_DestroyMoby__FP4MobybN21(GadgetBotController_GetInstance__Fv(), 1, 1, 1);
    }
}
