/* CanActivate2__25CasinoTouristPlayAnimProb -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the animation start with the probability set for this state.
 */

typedef struct CasinoTouristPlayAnimProb {
    char pad_00[0x18];
    float probability;                      /* 0x18 */
} CasinoTouristPlayAnimProb;

extern int rand(void);

int CanActivate2__25CasinoTouristPlayAnimProb(CasinoTouristPlayAnimProb *self)
{
    return rand() * (1.0f / 2147483648.0f) < self->probability;
}
