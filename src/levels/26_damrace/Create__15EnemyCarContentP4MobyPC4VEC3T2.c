/* Create__15EnemyCarContentP4MobyPC4VEC3T2 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a new enemy car at a point, standing on the given up vector and facing the
 * player's vehicle, and creates its shared vehicle parts.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Vehicle {
    VEC3 up;                                /* 0x00 */
    char pad_0C[0x88];
    float pushPos, pushVel;                 /* 0x94 */
    const struct Moby *obstacle;            /* 0x9C */
} Vehicle;

typedef struct Moby {
    MATRIX4 mat;                            /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    Vehicle *state;                         /* 0x58 */
} Moby;

typedef struct EnemyCarContent EnemyCarContent;

typedef struct MobyRef { Moby *moby; } MobyRef;
extern MobyRef g_cvPMoby;
extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Create__15EnemyCarContentP4MobyPC4VEC3T2(EnemyCarContent *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    Vehicle *vehicle = moby->state;
    VEC3 look;

    Vehicle_Init__FP7Vehicle(vehicle);
    vehicle->pushPos = 0.0f;
    vehicle->pushVel = 0.0f;
    moby->mode = 0;
    Vec3Copy(&moby->mat.pos, pos);
    Vec3Copy(&vehicle->up, up);
    Vec3Sub(&look, &g_cvPMoby.moby->mat.pos, &moby->mat.pos);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, &vehicle->up, &look);
    Vec3Copy(&moby->mat.up, &vehicle->up);
    moby->mat.lw = 0.0f;
    moby->mat.uw = 0.0f;
    moby->mat.aw = 0.0f;
    moby->mat.pw = 1.0f;
    vehicle->obstacle = 0;
    VehicleEnemy_Create__FP4Moby(moby);
}
