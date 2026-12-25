/* Create__17EnemyCycleContentP4MobyPC4VEC3T2 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a new enemy cycle on the track, turned towards the player, and starts its
 * vehicle.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;                            /* 0x00 */
    void *type;                             /* 0x40 */
    unsigned char index;                    /* 0x44 */
    unsigned char state;                    /* 0x45 */
    unsigned char fireState;                /* 0x46 */
    char pad_47[0xD];
    void *data;                             /* 0x54 */
    void *vars;                             /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct EnemyCycle {
    VEC3 up;                                /* 0x00 */
    char pad_0C[0x88];
    float pushPos;                          /* 0x94 */
    float pushVel;                          /* 0x98 */
    const Moby *obstacle;                   /* 0x9C */
} EnemyCycle;

struct EnemyCycleContent;

typedef struct MobyRef { Moby *moby; } MobyRef;

extern MobyRef g_cvPMoby;
extern void Vehicle_Init__FP7Vehicle(EnemyCycle *vehicle);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Fills the unused column of a transform. */
static __inline__ void SetLastColumn(MATRIX4 *m)
{
    m->lw = 0.0f;
    m->uw = 0.0f;
    m->aw = 0.0f;
    m->pw = 1.0f;
}

void Create__17EnemyCycleContentP4MobyPC4VEC3T2(struct EnemyCycleContent *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    EnemyCycle *v = moby->vars;
    VEC3 look;

    Vehicle_Init__FP7Vehicle(v);
    v->pushPos = 0.0f;
    v->pushVel = 0.0f;
    moby->state = 0;
    Vec3Copy(&moby->mat.pos, pos);
    Vec3Copy(&v->up, up);
    Vec3Sub(&look, &g_cvPMoby.moby->mat.pos, &moby->mat.pos);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, &v->up, &look);
    Vec3Copy(&moby->mat.up, &v->up);
    SetLastColumn(&moby->mat);
    v->obstacle = 0;
    VehicleEnemy_Create__FP4Moby(moby);
}
