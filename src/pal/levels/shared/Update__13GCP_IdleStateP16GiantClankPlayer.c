/* Update__13GCP_IdleStateP16GiantClankPlayer -- 644 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses the motion parameters of the idle state, reads the pad for the next
 * state, and plays a random gesture each time the gesture delay has run out.
 */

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
    Moby *moby;                 /* 0x260 */
    unsigned int flags;         /* 0x264 */
    char pad_268[0x14C];
    int unk_3B4;
    char pad_3B8[0x72C];
    float charge;               /* 0xAE4 */
    char pad_AE8[0x7];
    unsigned char coverEnabled; /* 0xAEF */
    char pad_AF0[0x48];
    unsigned int pressed;       /* 0xB38 */
    float stickLength;          /* 0xB3C */
    char pad_B40[0x30];
    MotionParams motion;        /* 0xB70 */
} GiantClankPlayer;

typedef struct GCP_IdleState {
    char pad_00[0x4];
    float gestureDelay;         /* 0x04 */
} GCP_IdleState;

extern MotionParams D_L05_00238218;
extern MotionParams D_L05_002381F8;
extern float fabsf(float x);
extern int rand(void);
extern int GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer(GiantClankPlayer *player);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GCP_AnimGetActive__FP16GiantClankPlayer(GiantClankPlayer *player);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

static __inline__ unsigned char IsNear(float a, float b, float tolerance)
{
    if (!(fabsf(a - b) <= tolerance)) {
        return 0;
    }
    return 1;
}

static __inline__ float RandRange(float min, float range)
{
    return rand() * 4.656613e-10f * range + min;
}

int Update__13GCP_IdleStateP16GiantClankPlayer(GCP_IdleState *self, GiantClankPlayer *player)
{
    int done;

    if (player->coverEnabled && GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer(player)) {
        player->motion = D_L05_00238218;
    } else {
        player->motion = D_L05_002381F8;
    }
    player->flags |= 2;
    if ((player->pressed & 0x80) && player->stickLength > 0.0001f) {
        return 2;
    }
    if (player->pressed & 0x20) {
        return 3;
    }
    if ((player->pressed & 0x10) && IsNear(player->charge, 1.0f, 0.00001f)) {
        return player->unk_3B4 ? 8 : 7;
    }
    if (player->stickLength > 0.0001f) {
        return 1;
    }
    done = MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1);
    if (GCP_AnimGetActive__FP16GiantClankPlayer(player) == 15) {
        if (self->gestureDelay < 0.0f && done) {
            GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, (rand() & 1) + 16, MOBY_GetMobyAnimTime__FPC4Moby(player->moby), 0.15f);
            self->gestureDelay = RandRange(2.0f, 4.0f);
        } else {
            self->gestureDelay -= 1.0f / 25.0f;
        }
    }
    return -1;
}
