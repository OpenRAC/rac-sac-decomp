/* Arena4_EnemyIsSudzed__FP4Moby -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any foam mesh of the enemy is visible. Two kinds of enemy never
 * carry foam.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
} Moby;

extern int MOBY_GetMeshGroupVisibility__FPC4MobyUc(const Moby *moby, unsigned char group);

int Arena4_EnemyIsSudzed__FP4Moby(Moby *moby)
{
    int i;

    if (moby->type->id == 0xE58DCD01 || moby->type->id == 0xF1B2B8B2) {
        return 0;
    }
    for (i = 2; i < 9; i++) {
        if (MOBY_GetMeshGroupVisibility__FPC4MobyUc(moby, i)) {
            return 1;
        }
    }
    return 0;
}
