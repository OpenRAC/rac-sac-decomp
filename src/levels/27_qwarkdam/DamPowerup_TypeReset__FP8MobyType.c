/* DamPowerup_TypeReset__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the powerups of the last run and restarts the drop timer.
 */

struct Moby;
struct MobyType;

extern unsigned char D_L27_003424D8[4];     /* kinds that are in the level now */
extern struct Moby *D_L27_0020BA60[2];      /* the first two powerups */
extern struct Moby *D_L27_0020BA5C;         /* the third powerup */
extern float D_L27_0020BA68;                /* time until the next drop */

void DamPowerup_TypeReset__FP8MobyType(struct MobyType *type)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        D_L27_003424D8[i] = 0;
    }
    D_L27_0020BA5C = 0;
    D_L27_0020BA68 = 0.01f;
    D_L27_0020BA60[0] = 0;
    D_L27_0020BA60[1] = 0;
}
