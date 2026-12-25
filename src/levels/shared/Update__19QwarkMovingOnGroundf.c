/* Update__19QwarkMovingOnGroundf -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Qwark on the ground: follows the stick, puts him back at his last position
 * for two of the results of the ground check, picks his speed from how far the stick
 * is pushed and plays the fitting animation.
 * The distance to the ground is asked for but not read, and the result of the animation
 * call is not used.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct PLAYER_GROUND_MOVES {
    float startSpeed;                       /* 0x00 */
    float endSpeed;                         /* 0x04 */
    unsigned int anim;                      /* 0x08 */
    char pad_0C[0xC];
    int transition;                         /* 0x18 */
} PLAYER_GROUND_MOVES;

typedef struct QWARK {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0xFC];
    float speedTarget;                      /* 0x138 */
    char pad_13C[0x28];
    float stick;                            /* 0x164 */
    float groundSpeed;                      /* 0x168 */
    char pad_16C[0x4];
    VEC3 lastPos;                           /* 0x170 */
    char pad_17C[0xE8];
    unsigned int flags;                     /* 0x264 */
} QWARK;


typedef struct QwarkStates {
    char pad_00[0x10];
    struct QWARK *player;                   /* 0x10 */
} QwarkStates;

typedef struct QwarkMovingOnGround {
    int unk_00;
    QwarkStates *states;                    /* 0x04 */
} QwarkMovingOnGround;

extern PLAYER_GROUND_MOVES g_qwark_gnd_move_spds[3];

extern void QWARK_UpdateControlsNormal_Analog__FP5QWARK(QWARK *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(QWARK *player);
extern int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC4 *pos, float range);
extern int PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(QWARK *player,
    const PLAYER_GROUND_MOVES *moves, float maxSpeed, float minSpeed, int index);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Update__19QwarkMovingOnGroundf(QwarkMovingOnGround *self, float time)
{
    float distance;
    int ground;
    QWARK *player = self->states->player;

    player->flags |= 0x20;
    QWARK_UpdateControlsNormal_Analog__FP5QWARK(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);
    ground = PLAYER_distToGround__FPfP4VEC4f(&distance, (VEC4 *)&player->pos, 0.7f);
    if (ground == 1 || ground == 5) {
        CopyVec3(&player->pos, &player->lastPos);
        if (player->groundSpeed < 0.005f) {
            player->groundSpeed = 0.005f;
        }
    } else {
        player->flags |= 2;
    }
    if (player->stick < 0.1f) {
        player->speedTarget = 0.0f;
    } else if (player->stick < 1.0f) {
        player->speedTarget = g_qwark_gnd_move_spds[1].startSpeed;
    } else {
        player->speedTarget = g_qwark_gnd_move_spds[2].startSpeed;
    }
    PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(player, g_qwark_gnd_move_spds,
        g_qwark_gnd_move_spds[2].endSpeed, g_qwark_gnd_move_spds[0].endSpeed, -1);
}
