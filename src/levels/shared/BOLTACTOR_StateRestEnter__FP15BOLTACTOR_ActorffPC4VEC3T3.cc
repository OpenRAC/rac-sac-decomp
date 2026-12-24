/* BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3 -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a record with a facing direction in the ground plane, given by its x
 * and z parts. It stores two axes derived from that direction and the
 * direction itself, a random value from the range -1 to 1, a random number
 * below 352 and the next number of a counter. It also stores the cell of a
 * grid in which the position of the record lies, limited to the grid size.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_151D40.cc.
 */

extern "C" {

struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct BoltActor {
    char pad_00[0x14];
    short unk_14;
    char pad_16[2];
    Vec3 unk_18;
    Vec3 unk_24;
    Vec3 direction;
    Vec3 position;
    char pad_48[0x60 - 0x48];
    float unk_60;
    unsigned int unk_64;
    int cellX;
    int cellZ;
    int unk_70;
} BoltActor;

typedef struct BoltActorGrid {
    char pad_0000[0x50];
    int counter;
    char pad_0054[0x1AB0 - 0x54];
    int cellsX;
    int cellsZ;
    char pad_1AB8[4];
    Vec3 origin;
} BoltActorGrid;

extern BoltActorGrid g_boltActor;
extern int rand(void);
extern float floorf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);

static inline void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

void BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3(BoltActor *o, Vec3 *up, Vec3 *alt, float x, float z)
{
    o->unk_14 = 2;

    Vec3 dir = { { { x, 0.0f, z } } };
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&o->unk_18, &o->unk_24, &dir, up, alt);
    Copy3(&o->direction, &dir);
    o->unk_60 = floorf((float)rand() * 4.6566129e-10f + 0.5f) * 2.0f - 1.0f;
    o->unk_64 = (unsigned int)rand() % 352;
    o->unk_70 = g_boltActor.counter++;

    int cx = (int)((o->position.x - g_boltActor.origin.x) * 0.0625f);
    int cz = (int)((o->position.z - g_boltActor.origin.z) * 0.0625f);
    o->cellX = Max(0, Min(cx, g_boltActor.cellsX - 1));
    o->cellZ = Max(0, Min(cz, g_boltActor.cellsZ - 1));
}
}
