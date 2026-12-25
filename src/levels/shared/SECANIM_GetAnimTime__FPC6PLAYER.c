/* SECANIM_GetAnimTime__FPC6PLAYER -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the time of the player's secondary animation, or zero when none plays.
 */

typedef struct {
    char pad_00[0x38];
    float time;                     /* 0x38 */
} SecondaryAnim;

typedef struct {
    char pad_00[0xC0];
    SecondaryAnim *secondary;       /* 0xC0 */
} MobyAnim;

typedef struct {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

float SECANIM_GetAnimTime__FPC6PLAYER(const PLAYER *player)
{
    SecondaryAnim *secondary = player->moby->anim->secondary;

    if (secondary == 0) {
        return 0.0f;
    }
    return secondary->time;
}
