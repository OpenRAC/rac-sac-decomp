/* ShardGun_ValidTarget__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a moby is a valid target of the shard gun: bit 1 of the flags in
 * its type's collision data is set, or the low four bits of the moby's flags are
 * 1 and the word at 0x10 of the collision data is not zero.
 */

typedef struct CollisionInfo {
    char pad_00[0x10];
    int field_10; /* 0x10 */
    char pad_14[0x28];
    unsigned int flags; /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision; /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
    char pad_44[0x20];
    unsigned int flags; /* 0x64 */
} Moby;

int ShardGun_ValidTarget__FP4Moby(Moby *moby)
{
    CollisionInfo *collision = moby->type->collision;

    if (collision->flags & 2) {
        return 1;
    }
    if ((moby->flags & 0xF) == 1) {
        int valid = 1;

        if (collision->field_10 == 0) {
            valid = 0;
        }
        return valid;
    }
    return 0;
}
