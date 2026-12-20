/* End__11LemurRanged -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random value between the two float bounds of a shared table and
 * stores it at offset 0x0C of the object.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_1BC6C8.c.
 */

extern float D_L18_0024CD08[];
extern int rand(void);

typedef struct LemurRanged {
    char pad00[0x0C];
    float f0C;
} LemurRanged;

void End__11LemurRanged(LemurRanged *self)
{
    float a = D_L18_0024CD08[0];
    float d = D_L18_0024CD08[1] - a;

    self->f0C = a + d * ((float)rand() * 4.6566129e-10f);
}
