/* Create__26EnemyEliteSpeedBoatContentP4MobyPC4VEC3T2 -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a new elite speed boat of the formation at its place, facing the player, and starts it
 * as an enemy vehicle.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 {
    VEC3 left;                  /* 0x00 */
    float leftW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 at;                    /* 0x20 */
    float atW;
    VEC3 pos;                   /* 0x30 */
    float posW;
} MATRIX4;

typedef struct Vehicle {
    VEC3 up;                    /* 0x00 */
    char pad_0C[0x88];
    float pushPos;              /* 0x94 */
    float pushVel;              /* 0x98 */
    const struct Moby *obstacle; /* 0x9C */
} Vehicle;

typedef struct Moby {
    MATRIX4 mat;                /* 0x00 */
    char pad_40[5];
    unsigned char state;        /* 0x45 */
    char pad_46[0x12];
    Vehicle *vars;              /* 0x58 */
} Moby;

struct EnemyEliteSpeedBoatContent;
typedef struct PlayerRef { Moby *moby; } PlayerRef;
extern PlayerRef g_cvPMoby;
extern void Vehicle_Init__FP7Vehicle(Vehicle *vehicle);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Fills the unused column of a transform. */
static __inline__ void SetLastColumn(MATRIX4 *m)
{
    m->leftW = 0.0f;
    m->upW = 0.0f;
    m->atW = 0.0f;
    m->posW = 1.0f;
}

/* Scales the model evenly. */
static __inline__ void Scale(MATRIX4 *m, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, m, scale, scale, scale);
}

void Create__26EnemyEliteSpeedBoatContentP4MobyPC4VEC3T2(struct EnemyEliteSpeedBoatContent *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    Vehicle *v = moby->vars;
    VEC3 look;

    Vehicle_Init__FP7Vehicle(v);
    v->pushPos = 0.0f;
    v->pushVel = 0.0f;
    moby->state = 0;
    Vec3Copy(&moby->mat.pos, pos);
    Vec3Copy(&v->up, up);
    Vec3Subtract(&look, &g_cvPMoby.moby->mat.pos, &moby->mat.pos);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, &v->up, &look);
    Vec3Copy(&moby->mat.up, &v->up);
    SetLastColumn(&moby->mat);
    Scale(&moby->mat, 0.2f);
    v->obstacle = 0;
    VehicleEnemy_Create__FP4Moby(moby);
}
