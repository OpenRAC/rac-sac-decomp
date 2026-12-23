/* EnemyWave_Add__FP4MobyT0PFP4Moby_v -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends an object and its callback to a wave and sets three flag bits of
 * the object.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1661E0.c.
 */

struct Child {
    char *members[12];
    int values[12];
    char pad_60[8];
    unsigned char count;
};

void EnemyWave_Add__FP4MobyT0PFP4Moby_v(char *object, char *member, int value)
{
    struct Child *child = *(struct Child **)(object + 0x58);
    child->members[child->count] = member;
    child->values[child->count] = value;
    *(unsigned int *)(member + 0x64) |= 0x430u;
    child->count++;
}
