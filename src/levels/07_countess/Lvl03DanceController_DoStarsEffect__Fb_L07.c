/* Lvl03DanceController_DoStarsEffect__Fb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the circling stars around the player or around the Countess.
 */

typedef struct Moby Moby;
typedef struct BoneOrbiterConfig BoneOrbiterConfig;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern char D_L07_0039CF30[];
extern char D_L07_0039CF68[];
extern Moby *Countess_GetInstance__Fv(void);
extern void BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(Moby *moby, const BoneOrbiterConfig *config);

void Lvl03DanceController_DoStarsEffect__Fb(int onPlayer)
{
    if (onPlayer) {
        BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(g_pActivePlayer->moby,
                                                        (const BoneOrbiterConfig *)D_L07_0039CF30);
    } else {
        BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(Countess_GetInstance__Fv(),
                                                        (const BoneOrbiterConfig *)D_L07_0039CF68);
    }
}
