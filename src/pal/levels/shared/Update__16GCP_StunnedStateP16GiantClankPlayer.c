/* Update__16GCP_StunnedStateP16GiantClankPlayer -- 160 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the stun animation once, then its loop for a second and a half, and
 * leaves for state 13.
 */

typedef struct Moby Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} GiantClankPlayer;

typedef struct StunnedState {
    int unk_00;
    unsigned int startFrame;    /* 0x04 */
    int unk_08;
    float time;                 /* 0x0C */
} StunnedState;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);

int Update__16GCP_StunnedStateP16GiantClankPlayer(StunnedState *self, GiantClankPlayer *player)
{
    if (MOBY_GetMobyAnim__FPC4Moby(player->moby) == 0x1C) {
        self->time += 1.0f / 25.0f;
        if (self->time >= 1.5f) {
            return 13;
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0x1C, 0.0f, 0.15f);
    }
    return -1;
}
