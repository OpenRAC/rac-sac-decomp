/* Create__21EnemySpeedBoatContentP4MobyPC4VEC3T2 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places an enemy speed boat on the track, upright and turned to the player, with no push
 * and no obstacle, and registers it as an enemy vehicle.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Vehicle {
    VEC3 up;                    /* 0x00 */
    char pad_0C[0x88];
    float pushPos, pushVel;     /* 0x94 */
    const struct Moby *obstacle;    /* 0x9C */
} Vehicle;

typedef struct Moby {
    VEC3 left; float leftW;     /* 0x00 */
    VEC3 up; float upW;         /* 0x10 */
    VEC3 at; float atW;         /* 0x20 */
    VEC3 pos; float posW;       /* 0x30 */
    char pad_40[5];
    unsigned char state;        /* 0x45 */
    char pad_46[0x12];
    Vehicle *vars;              /* 0x58 */
} Moby;

struct EnemySpeedBoatContent;

extern struct { Moby *moby; } g_cvPMoby;
extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void Create__21EnemySpeedBoatContentP4MobyPC4VEC3T2(struct EnemySpeedBoatContent *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    Vehicle *vars = moby->vars;
    VEC3 look;

    Vehicle_Init__FP7Vehicle(vars);
    vars->pushPos = 0.0f;
    vars->pushVel = 0.0f;
    moby->state = 0;
    Copy(&moby->pos, pos);
    Copy(&vars->up, up);
    Subtract(&look, &g_cvPMoby.moby->pos, &moby->pos);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->left, &moby->at, &vars->up, &look);
    Copy(&moby->up, &vars->up);
    moby->leftW = 0.0f;
    moby->upW = 0.0f;
    moby->atW = 0.0f;
    moby->posW = 1.0f;
    vars->obstacle = 0;
    VehicleEnemy_Create__FP4Moby(moby);
}
