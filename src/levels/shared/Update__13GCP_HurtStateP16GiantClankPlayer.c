/* Update__13GCP_HurtStateP16GiantClankPlayer -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the hurt state until its animation is over, then asks for the walk
 * state when the stick is pushed or for the idle state when it is not.
 */

typedef struct GiantClankPlayer {
    char pad_000[0x264];
    unsigned int flags;     /* 0x264 */
    char pad_268[0x8D4];
    float stickLength;      /* 0xB3C */
} GiantClankPlayer;

typedef struct GCP_HurtState GCP_HurtState;

extern int GCP_AnimGetActive__FP16GiantClankPlayer(GiantClankPlayer *self);
extern int GCP_AnimIsDone__FP16GiantClankPlayer(GiantClankPlayer *self);

static __inline__ int IsAnimActive(GiantClankPlayer *player, int anim)
{
    return GCP_AnimGetActive__FP16GiantClankPlayer(player) == anim;
}

static __inline__ int IsHurtOver(GiantClankPlayer *player)
{
    return !IsAnimActive(player, 10) || GCP_AnimIsDone__FP16GiantClankPlayer(player);
}

int Update__13GCP_HurtStateP16GiantClankPlayer(GCP_HurtState *self, GiantClankPlayer *player)
{
    unsigned char done;

    player->flags |= 2;
    done = IsHurtOver(player);
    if (done) {
        if (player->stickLength > 0.0001f) {
            return 1;
        }
        return 0;
    }
    return -1;
}
