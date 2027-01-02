/* Skier_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i -- 568 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses the goal of the frame. An obstacle in the way either moves the goal,
 * makes the skier jump, or puts the formation in single file. Returns whether
 * the goal was changed to avoid something.
 *
 * Adapted from rac-sac-decomp src/levels/17_race/EnemyJetSki_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;

typedef struct Moby {
    MATRIX4 mat;
    char pad_40[5];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47;
    struct ANIM_Mixer *anim;   /* 0x48 */
    char pad_4C[8];
    void *data;             /* 0x54 */
    void *vars;             /* 0x58 */
    char pad_5C[0x1C];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

typedef struct VehicleHit {
    char pad_00[0xC];
    unsigned short flags;   /* 0x0C */
    char pad_0E[0xA];
} VehicleHit;

typedef struct Skier {
    VEC3 up;                /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround; /* 0x1E */
    char pad_1F[0x15];
    VEC3 impulse;           /* 0x34 */
    int unk_40;
    VEC3 velocity;          /* 0x44 */
    float gravityVel;       /* 0x50 */
    char pad_54[0xC];
    VehicleHit hits[2];     /* 0x60 */
    const void *vtable;     /* 0x90 */
    float pushPos, pushVel; /* 0x94 */
    const Moby *obstacle;   /* 0x9C */
    int bodyAnim;           /* 0xA0 */
} Skier;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }

/* Blends to a new animation of the whole body. */
static __inline__ void SetBodyAnim(Moby *moby, int anim)
{
    ((Skier *)moby->vars)->bodyAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}

typedef struct Formation {
    char pad_00[0xD];
    unsigned char singleFile;   /* 0x0D */
} Formation;

extern Moby *g_cvPMoby;
extern const VEC3 *ClankVehicle_GetVelocity__FPC4Moby(const Moby *m);
extern void VehicleFormation_SetSingleFile__FP4Moby(Moby *f);
extern int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *goal, const Moby **hit, const VEC3 *dir, unsigned mask, VEC3 *extra);
extern int VehicleObstacle_InPlayerReaction__FPC4MobyPC4VEC3T1(const Moby *obstacle, const VEC3 *pos, const VEC3 *vel);
extern int VehicleObstacle_GetJumpReaction__FPC4Moby(const Moby *obstacle);

static __inline__ int Avoids(int reaction) { return reaction != 0 && reaction != 4; }

static __inline__ int IsSpreadOut(const Formation *f) { return f->singleFile != 1; }

/* Leaves the ground. */
static __inline__ void Jump(Moby *moby, Skier *v)
{
    v->onGround = 0;
    v->gravityVel = 2.5f * (1.0f / 25.0f);
    SetBodyAnim(moby, 14);
}

int Skier_ReactToObstacles__FP4MobyT0P4VEC3PC4VEC3i(Moby *moby, Moby *formation, VEC3 *goal, const VEC3 *target, int single)
{
    Skier *v = moby->vars;
    Moby *player = g_cvPMoby;
    const Moby *obstacle;
    int avoid = 1;
    int reaction, jump, free;

    Vec3Copy(goal, &moby->mat.pos);
    reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(goal, &obstacle, &v->impulse, 0x17, 0);
    if (reaction == 2) {
        const VEC3 *velocity = ClankVehicle_GetVelocity__FPC4Moby(player);

        if (VehicleObstacle_InPlayerReaction__FPC4MobyPC4VEC3T1(obstacle, &player->mat.pos, velocity)) {
            avoid = 0;
            Vec3Copy(goal, target);
        }
    } else if (reaction == 1 && v->onGround && v->obstacle != obstacle) {
        avoid = 0;
        Vec3Copy(goal, target);
        jump = VehicleObstacle_GetJumpReaction__FPC4Moby(obstacle);
        free = IsSpreadOut(formation->data) || !single;
        if (jump == 1) {
            Jump(moby, v);
            v->obstacle = obstacle;
        } else if (jump == 2 && free) {
            v->obstacle = obstacle;
        }
    } else {
        if (reaction == 4)
            VehicleFormation_SetSingleFile__FP4Moby(formation);
        Vec3Copy(goal, target);
        reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(goal, &obstacle, &v->impulse, 0x10, 0);
        avoid = Avoids(reaction);
        if (reaction == 4)
            VehicleFormation_SetSingleFile__FP4Moby(formation);
    }
    return avoid;
}
