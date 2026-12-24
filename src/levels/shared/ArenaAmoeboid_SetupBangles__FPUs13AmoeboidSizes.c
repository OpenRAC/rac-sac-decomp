/* ArenaAmoeboid_SetupBangles__FPUs13AmoeboidSizes -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the optional mesh groups of an amoeboid of size 1 or 2, then shows up to two
 * random ones, and always the first one for size 2. Other sizes are left alone.
 */

extern int rand(void);
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsSize(int size, int wanted)
{
    return size == wanted;
}

static __inline__ Bool HasNoBangles(int size)
{
    Bool result;

    result.value = !IsSize(size, 1) && !IsSize(size, 2);
    return result;
}

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

void ArenaAmoeboid_SetupBangles__FPUs13AmoeboidSizes(unsigned short *mask, int size)
{
    unsigned int i;
    unsigned int count;

    if (HasNoBangles(size).value) {
        return;
    }
    for (i = 1; i < 10; i++) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, i, 0);
    }
    count = RandomIndex(3);
    for (i = 0; i < count; i++) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, RandomIndex(7) + 2, 1);
    }
    if (size == 2) {
        MOBY_SetGroupVisibilityMask__FPUsUcb(mask, 1, 1);
    }
}
