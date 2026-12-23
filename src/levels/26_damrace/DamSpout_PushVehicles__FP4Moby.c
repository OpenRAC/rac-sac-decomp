/* DamSpout_PushVehicles__FP4Moby -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the vehicles that stand in the water jet of the spout away from it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

typedef struct Vehicle {
    char pad_00[0x34];
    float sidePush;                 /* 0x34 */
} Vehicle;

extern const VEC3 D_L26_00235820;   /* half size of the water jet */

extern unsigned int MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(
    Moby **found, int max, const VEC3 *center, const VEC3 *halfSize, int a4, int a5, int a6);
extern Vehicle *VehicleEnemy_GetVehicleEnemy__FP4Moby(Moby *moby);

#define MAX_VEHICLES 32
#define CLANK_HOVER_CAR 0x8C087747
#define JET_LENGTH 26.0f

/* A vector along the x axis. */
#define SIDE_VEC3(distance)                                             \
    ({                                                                  \
        VEC3 side = { distance };                                       \
        side;                                                           \
    })

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void DamSpout_PushVehicles__FP4Moby(Moby *self)
{
    Moby *found[MAX_VEHICLES] = { 0 };
    VEC3 offset;                    /* from the spout to the middle of its jet */
    unsigned int count;
    unsigned int i;

    offset = SIDE_VEC3(self->forward.x * JET_LENGTH * 0.5f);
    {
        VEC3 halfSize = D_L26_00235820;
        VEC3 center;

        AddVec3(&center, &self->pos, &offset);
        count = MOBYCOLL_FindMobysInAABB__FPP4MobyiPC4VEC3T2iii(found, MAX_VEHICLES, &center,
                                                               &halfSize, 0x29, 1, 0x8002);
    }
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];
        Vehicle *vehicle;

        if (moby->type->id == CLANK_HOVER_CAR) {
            if (self->pos.y + 0.9f < moby->pos.y)
                continue;
            vehicle = moby->state;
        } else {
            vehicle = VehicleEnemy_GetVehicleEnemy__FP4Moby(moby);
        }
        vehicle->sidePush += self->forward.x * 0.9f;
    }
}
