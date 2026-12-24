/* Create__18EnemyJetSkiContentP4MobyPC4VEC3T2 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places an enemy jet ski at a position, turned towards the player's vehicle, and
 * registers it with the enemy vehicles.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct AnimSet {
    char pad00[0x88];
    char instance[0x44];    /* 0x88 */
    char **animations;      /* 0xCC */
} AnimSet;

typedef struct MobyType { char pad00[0x30]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;   /* 0x40 */
    unsigned char index, state, fireState, pad47;
    AnimSet *animSet;       /* 0x48 */
    char pad4C[0xC];
    void *vars;             /* 0x58 */
    char pad5C[8];
    unsigned flags;         /* 0x64 */
} Moby;

typedef struct ANIM_Secondary { char *instance; int pad04[2]; float weight; } ANIM_Secondary;
typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;
typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;

typedef struct VehicleHit {
    char pad00[0xC];
    unsigned short flags;
    char pad0E[0xA];
} VehicleHit;

/* State of the enemy jet ski. */
typedef struct VehicleEnemy {
    VEC3 up;                /* 0x00 */
    char pad0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad1F[0xD];
    float speed;            /* 0x2C */
    float friction;         /* 0x30 */
    VEC3 impulse;           /* 0x34 */
    int pad40;
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    const void *vtable;     /* 0x90 */
    float pushPos, pushVel; /* 0x94 */
    const Moby *obstacle;   /* 0x9C */
    int bodyAnim;           /* 0xA0 */
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char padB8[8];
    ANIM_Manipulator body;  /* 0xC0 */
    ANIM_Manipulator gunner; /* 0xF4 */
    QUAT torso;             /* 0x128 */
    QUAT lean;              /* 0x138 */
    float turnSpeed;        /* 0x148 */
    float leanAngle;        /* 0x14C */
    VEC3 lastPos;           /* 0x150 */
    float pathSpeed;        /* 0x15C */
    int burst;              /* 0x160 */
    char charge[0x28];      /* 0x164 */
    Moby *link;             /* 0x18C */
    unsigned char bigShot;  /* 0x190 */
    char pad191[7];
    unsigned char rammed;   /* 0x198 */
    char pad199[0x37];
    SoundCrossfader engine; /* 0x1D0 */
    SoundCrossfader splash; /* 0x1E4 */
} VehicleEnemy;

struct EnemyJetSkiContent;
typedef struct PlayerVehicle { Moby *moby; } PlayerVehicle;
extern PlayerVehicle g_cvPMoby;
extern void Vehicle_Init__FP7Vehicle(void *vehicle);
extern void VehicleEnemy_Create__FP4Moby(Moby *m);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }

/* Clears the fourth column of the matrix. */
static __inline__ void MakeAffine(MATRIX4 *m)
{
    m->lw = 0.0f;
    m->uw = 0.0f;
    m->aw = 0.0f;
    m->pw = 1.0f;
}

void Create__18EnemyJetSkiContentP4MobyPC4VEC3T2(struct EnemyJetSkiContent *self, Moby *moby, const VEC3 *pos, const VEC3 *up)
{
    VehicleEnemy *v = moby->vars;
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
    MakeAffine(&moby->mat);
    v->obstacle = 0;
    VehicleEnemy_Create__FP4Moby(moby);
}
