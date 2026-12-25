/* ENEMYTARGET_IsValidTarget__FUi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an index names a target record that holds a moby.
 */

typedef struct Moby Moby;

typedef struct EnemyTarget {
    char pad_00[0x5C];
    Moby *moby;            /* 0x5C */
    float aimOffsetY;      /* 0x60 */
} EnemyTarget;             /* 0x64 */

extern EnemyTarget D_L01_0031AB40[];

/* A truth value of one byte, as an inline method returns it. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsValid(unsigned int index)
{
    Bool valid;

    valid.value = index < 16 && D_L01_0031AB40[index].moby != 0;
    return valid;
}

int ENEMYTARGET_IsValidTarget__FUi(unsigned int index)
{
    return IsValid(index).value;
}
