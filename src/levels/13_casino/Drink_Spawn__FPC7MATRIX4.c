/* Drink_Spawn__FPC7MATRIX4 -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one of the four kinds of drink, picked at random, at the given
 * placement.
 */

struct Moby;
struct MATRIX4;

extern int rand(void);
extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *m, int n);

struct Moby *Drink_Spawn__FPC7MATRIX4(const struct MATRIX4 *place)
{
    struct Moby *drink;
    float pick = rand() * (1.0f / 2147483648.0f);

    if (pick <= 0.25f) {
        drink = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFAEA8261, 0x64046AB3, place, 0);
    } else if (pick <= 0.5f) {
        drink = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFAEA8261, 0x238C6EFD, place, 0);
    } else if (pick <= 0.75f) {
        drink = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFAEA8261, 0xC97AAB92, place, 0);
    } else {
        drink = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xFAEA8261, 0xA25D6415, place, 0);
    }
    return drink;
}
