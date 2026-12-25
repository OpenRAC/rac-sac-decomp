/* Update__27GCP_MegaBlasterPullOutStateP16GiantClankPlayer -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the giant Clank toward the target of his blaster by steering the stick
 * values at it. A push of the stick with button 0x80 held leads to state 2, the
 * unfolded blaster to state 9.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MoveParams {
    int w[7];
} MoveParams;

typedef struct Moby Moby;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0xA];
    unsigned char phase;    /* 0x46 */
};

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int flags;             /* 0x264 */
    char pad_268[0x14C];
    Moby *blaster;                  /* 0x3B4 */
    char pad_3B8[0x780];
    unsigned int buttons;           /* 0xB38 */
    float stickLength;              /* 0xB3C */
    VEC2 stick;                     /* 0xB40 */
    float stickYaw;                 /* 0xB48 */
    char pad_B4C[0x24];
    MoveParams move;                /* 0xB70 */
} GiantClankPlayer;

extern MoveParams D_L05_002381D8;
extern MoveParams D_L05_002381F8;
extern float sqrtf(float x);
extern int GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(Moby *blaster, VEC3 *pos);
extern float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC2(const GiantClankPlayer *player, const VEC2 *direction);

static __inline__ void Normalize2(VEC2 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->y = scale * v->y;
}

int Update__27GCP_MegaBlasterPullOutStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    VEC3 target;

    player->flags |= 2;
    if ((player->buttons & 0x80) && player->stickLength > 0.0001f) {
        return 2;
    }
    if (GiantQwarkBlaster_GetTargetPos__FP4MobyP4VEC3(player->blaster, &target)) {
        VEC2 *stick = &player->stick;

        stick->x = target.x - player->moby->pos.x;
        stick->y = target.z - player->moby->pos.z;
        Normalize2(stick);
        player->stickLength = 1.0f;
        player->stickYaw = GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC2(player, stick);
        player->move = D_L05_002381F8;
    } else {
        player->move = D_L05_002381D8;
    }
    return player->blaster->phase != 2 ? -1 : 9;
}
