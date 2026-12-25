/* VehicleEnemy_Create__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an enemy vehicle: it starts forward at the speed of the player vehicle,
 * registers as a dynamic object and sets up its two grid entries.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

/* Entry of a moby in the collision grid. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                         /* 0x0E */
    char pad_0F;
    struct Moby *moby;                          /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct VehicleEnemy {
    char pad_00[0x2C];
    float speed;                                /* 0x2C */
    float friction;                             /* 0x30 */
    VEC3 impulse;                               /* 0x34 */
    char pad_40[0x20];
    WorldGridTransientLink links[2];            /* 0x60 */
} VehicleEnemy;

typedef struct Moby {
    VEC3 left; float leftW;                 /* 0x00 */
    VEC3 up; float upW;                     /* 0x10 */
    VEC3 at; float atW;                     /* 0x20 */
    VEC3 pos; float posW;                   /* 0x30 */
    char pad_40[0x18];
    struct VehicleEnemy *state;             /* 0x58 */
} Moby;

extern void VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(VehicleEnemy **enemy, struct Moby *moby);
extern Moby *g_cvPMoby;
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

static __inline__ void Vec3Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void InitLink(WorldGridTransientLink *link, Moby *moby)
{
    link->moby = moby;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
}

void VehicleEnemy_Create__FP4Moby(Moby *moby)
{
    VehicleEnemy *enemy;

    VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(&enemy, moby);
    enemy->speed = ClankVehicle_GetSpeed__FPC4Moby(g_cvPMoby);
    Vec3Scale(&enemy->impulse, &moby->at, enemy->speed);
    VehicleSection_RegisterDynamicMoby__FP4Moby(moby);
    InitLink(&enemy->links[0], moby);
    InitLink(&enemy->links[1], moby);
}
