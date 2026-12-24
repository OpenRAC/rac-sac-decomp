/* JackBomb_AllDead__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether none of the bombs is in use any more.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[0xC];
    unsigned short numAlive;        /* 0x4C */
} MobyType;

extern MobyType *MOBY_GetType__FUi(unsigned int id);

int JackBomb_AllDead__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0x0E3225A4);
    Moby *bomb = type->mobys;
    Moby *end = bomb + type->numMobys;

    for (; bomb != end; bomb++) {
        if (bomb->flags & 1)
            return 0;
    }
    return 1;
}
