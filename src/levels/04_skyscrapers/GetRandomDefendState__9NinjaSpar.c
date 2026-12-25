/* GetRandomDefendState__9NinjaSpar -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks one of the two defending substates at random.
 */

struct NinjaSpar;

extern int rand(void);

int GetRandomDefendState__9NinjaSpar(struct NinjaSpar *self)
{
    return (rand() & 1) ? 2 : 3;
}
