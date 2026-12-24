/* Spotlight_UpdatePos__FP9SpotlightPC4VEC3 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the spotlight to a new position and refreshes what depends on it.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Spotlight {
    char pad_00[0x24];
    VEC3 pos;                       /* 0x24 */
} Spotlight;

extern void func_L01_116B18(Spotlight *light);

void Spotlight_UpdatePos__FP9SpotlightPC4VEC3(Spotlight *self, const VEC3 *pos)
{
    self->pos = *pos;
    func_L01_116B18(self);
}
