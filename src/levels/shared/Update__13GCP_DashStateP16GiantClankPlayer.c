/* Update__13GCP_DashStateP16GiantClankPlayer -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Holds the stick at the dash direction while the dash counter runs, then sets
 * other motion parameters until the animation is over and picks the next state.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct Moby Moby;

typedef struct MotionParams {
    float speedMin;     /* 0x00 */
    float speedMax;     /* 0x04 */
    float moveRate;     /* 0x08 */
    float moveDecay;    /* 0x0C */
    float turnLimit;    /* 0x10 */
    float turnRate;     /* 0x14 */
    float turnDecay;    /* 0x18 */
} MotionParams;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;             /* 0x260 */
    char pad_264[0x888];
    unsigned char dashing;  /* 0xAEC */
    char pad_AED[0x4B];
    unsigned int pressed;   /* 0xB38 */
    float stickLength;      /* 0xB3C */
    VEC2 stickDirection;    /* 0xB40 */
    float stickYaw;         /* 0xB48 */
    char pad_B4C[0x24];
    MotionParams motion;    /* 0xB70 */
} GiantClankPlayer;

typedef struct GCP_DashState {
    char pad_00[0x4];
    float yaw;              /* 0x04 */
    VEC2 direction;         /* 0x08 */
    int framesLeft;         /* 0x10 */
} GCP_DashState;

extern MotionParams D_L05_002381D8;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

int Update__13GCP_DashStateP16GiantClankPlayer(GCP_DashState *self, GiantClankPlayer *player)
{
    player->dashing = 1;
    self->framesLeft--;
    if (self->framesLeft > 0) {
        player->stickLength = 1.0f;
        player->stickYaw = self->yaw;
        player->stickDirection = self->direction;
        return -1;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        if (player->pressed & 0x20) {
            return 3;
        }
        if (player->stickLength > 0.0001f) {
            return 1;
        }
        return 0;
    }
    player->motion = D_L05_002381D8;
    return -1;
}
