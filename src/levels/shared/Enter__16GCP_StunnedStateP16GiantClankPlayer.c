/* Enter__16GCP_StunnedStateP16GiantClankPlayer -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the stunned state: starts the stun animation, loads the movement
 * parameters, notes the start frame, spawns the orbiting effect and hides the weapon.
 */

typedef struct MoveParams {
    int w[7];
} MoveParams;

typedef struct Moby Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x90C];
    MoveParams move;                /* 0xB70 */
} GiantClankPlayer;

typedef struct StunnedState {
    int unk_00;
    unsigned int startFrame;    /* 0x04 */
    int unk_08;
    float time;                 /* 0x0C */
} StunnedState;

typedef struct BoneOrbiterConfig BoneOrbiterConfig;

extern unsigned int g_frameCount;
extern MoveParams D_L05_002381D8;
extern BoneOrbiterConfig D_L05_00336960;
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern void BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(Moby *moby, const BoneOrbiterConfig *config);
extern void GCP_HideWeapon__FP6PLAYER(GiantClankPlayer *player);

void Enter__16GCP_StunnedStateP16GiantClankPlayer(StunnedState *self, GiantClankPlayer *player)
{
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x1F, 0.0f, 0.15f);
    player->move = D_L05_002381D8;
    self->startFrame = g_frameCount;
    self->time = 0.0f;
    BoneOrbiter_Spawn__FP4MobyPC17BoneOrbiterConfig(player->moby, &D_L05_00336960);
    GCP_HideWeapon__FP6PLAYER(player);
}
