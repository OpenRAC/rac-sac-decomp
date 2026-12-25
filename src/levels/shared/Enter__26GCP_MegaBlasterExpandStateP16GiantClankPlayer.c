/* Enter__26GCP_MegaBlasterExpandStateP16GiantClankPlayer -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Entering the mega-blaster expand state: starts the expand animation and tells the blaster to unfold.
 */

typedef struct Moby Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x150];
    Moby *blaster;                  /* 0x3B4 */
} GiantClankPlayer;

extern void GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(GiantClankPlayer *player, int anim, float time, float blend);
extern void GiantQwarkBlaster_MegaBlasterExpand__FP4Moby(Moby *blaster);

void Enter__26GCP_MegaBlasterExpandStateP16GiantClankPlayer(void *self, GiantClankPlayer *player)
{
    GCP_AnimBlendActive__FP16GiantClankPlayer10GCP_AnimIDff(player, 0xF, 0.0f, 0.15f);
    GiantQwarkBlaster_MegaBlasterExpand__FP4Moby(player->blaster);
}
