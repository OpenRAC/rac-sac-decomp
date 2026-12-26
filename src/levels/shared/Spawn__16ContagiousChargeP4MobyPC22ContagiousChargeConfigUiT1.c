/* Spawn__16ContagiousChargeP4MobyPC22ContagiousChargeConfigUiT1 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a charge that jumps from object to object: stores its settings and, when
 * two or more jumps are left, looks for the next target near the object. The object
 * itself is passed over in the list when its flags allow it.
 *
 * The retail code reads each entry of the list before it checks that the list holds
 * it: the first one also when nothing was found, and the one behind the last when the
 * object itself is all that was found. It also tests the flags of the object again
 * for every entry, although they do not change.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct ContagiousChargeConfig {
    int lifetime;                   /* 0x00 */
    unsigned int duration;          /* 0x04 */
} ContagiousChargeConfig;

typedef struct VTableEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*fn)();                   /* 0x04 */
} VTableEntry;

typedef struct ContagiousCharge {
    char pad_00[8];
    const VTableEntry *vtable;      /* 0x08 */
    const ContagiousChargeConfig *config; /* 0x0C */
    Moby *target;                   /* 0x10 */
    Moby *source;                   /* 0x14 */
    unsigned int timer;             /* 0x18 */
    unsigned int jumps;             /* 0x1C */
    Moby *owner;                    /* 0x20 */
} ContagiousCharge;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *center, float radius, int include, int exclude, int flags, int category);

void Spawn__16ContagiousChargeP4MobyPC22ContagiousChargeConfigUiT1(ContagiousCharge *self, Moby *moby,
    const ContagiousChargeConfig *config, unsigned int jumps, Moby *source)
{
    Moby *found[32];
    unsigned int count;
    unsigned int i;

    self->config = config;
    self->owner = moby;
    self->timer = config->lifetime;
    self->source = source;
    self->vtable[3].fn((char *)self + self->vtable[3].delta);
    self->jumps = jumps;
    if (jumps >= 2) {
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
            found, 32, &moby->pos, 3.5f, 0x69, 1, 2, 1);
        i = 0;
        while (found[i] == moby && i < count && (moby->flags & 0x40F) == 1)
            i++;
        if (i < count && found[i] != moby) {
            self->target = found[i];
            return;
        }
    }
    self->target = 0;
}
