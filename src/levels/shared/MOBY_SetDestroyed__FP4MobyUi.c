/* MOBY_SetDestroyed__FP4MobyUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the two-bit destroyed state of an object and keeps the count of destroyed
 * objects of its type.
 */

#define MOBY_DESTROYED_MASK 6

typedef struct MobyType {
    char pad_00[0x4E];
    unsigned short destroyedCount;      /* 0x4E */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x20];
    int flags;                          /* 0x64 */
} Moby;

static __inline__ int IsAlive(const Moby *moby)
{
    return (moby->flags & MOBY_DESTROYED_MASK) == 0;
}

void MOBY_SetDestroyed__FP4MobyUi(Moby *moby, unsigned int destroyed)
{
    int alive = destroyed == 0;

    if (IsAlive(moby) != alive && moby->type != 0) {
        if (alive) {
            moby->type->destroyedCount--;
        } else {
            moby->type->destroyedCount++;
        }
    }
    moby->flags = (moby->flags & ~MOBY_DESTROYED_MASK) | ((destroyed & 3) << 1);
}
