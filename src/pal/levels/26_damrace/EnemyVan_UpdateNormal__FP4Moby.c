/* EnemyVan_UpdateNormal__FP4Moby -- 1288 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Normal driving of the enemy van: stays ahead of the player while avoiding the
 * obstacles, applies gravity, and drops mines whenever its timer runs out.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
typedef struct MobyModel { char pad00[0x20]; unsigned int id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;           /* 0x40 */
    unsigned char index;            /* 0x44 */
    unsigned char state;            /* 0x45 */
    char pad46[0x12];
    void *vars;                     /* 0x58 */
    char pad5C[8];
    unsigned int flags;             /* 0x64 */
    char pad68[8];
    float timer;                    /* 0x70 */
} Moby;

/* State of the van; the first part is common to the enemy vehicles. */
typedef struct EnemyVan {
    VEC3 up;                        /* 0x00 */
    char pad0C[0x12];
    unsigned char onGround;         /* 0x1E */
    char pad1F[0x15];
    VEC3 impulse;                   /* 0x34 */
    int pad40;
    VEC3 velocity;                  /* 0x44 */
    float gravityVel;               /* 0x50 */
    char pad54[0x3C];
    float yaw;                      /* 0x90 */
    float yawVel;                   /* 0x94 */
    VEC3 lastPos;                   /* 0x98 */
    unsigned char wasOnGround;      /* 0xA4 */
} EnemyVan;

typedef struct VehicleConfig { int data[9]; float radius; int tail[10]; } VehicleConfig;
typedef struct VehicleEnemyConfig { int data[6]; } VehicleEnemyConfig;

extern Moby *g_cvPMoby;
extern const VehicleConfig D_L26_00203B90;
extern const VehicleEnemyConfig D_L26_002374D8;
extern const VEC3 D_L26_002374B0[3];            /* where the mines are dropped */

extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *m);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *m);
extern int VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(VEC3 *goal, const Moby **hit, const VEC3 *dir, unsigned int mask, VEC3 *extra);
extern int VehicleObstacle_MakeValidPos__FP4VEC3(VEC3 *pos);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **moby);
extern void VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi(VEC3 *pos, float radius, int section);
extern void VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(Moby *m, VEC3 *look, const VEC3 *goal, float yaw, int avoid, const VehicleEnemyConfig *c);
extern void EnemyVan_Ignore__FP4Mobyb(Moby *moby, int ignore);
extern int Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(Moby *m, const VehicleConfig *c, unsigned char *hit);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void VehicleEnemy_Moved__FP4Moby(Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void SnowmobileMine_Create__FP4MobyPC4VEC3(Moby *owner, const VEC3 *pos);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x + b->x; out->y = a->y + b->y; out->z = a->z + b->z; }
static __inline__ int HasId(const Moby *moby, unsigned int id) { return moby->type->models[moby->index].id == id; }

/* Critically damped spring; step is the frequency times the frame time and
 * decay is exp(-step). */
static __inline__ float Spring(float *vel, float d, float step, float decay)
{
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *vel = v - n * step;
    return n;
}

/* Points the model along the vehicle and scales it. */
static __inline__ void Orient(Moby *moby, const VEC3 *up, const VEC3 *look, float scale)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->mat.left, &moby->mat.at, up, look);
    Vec3Copy(&moby->mat.up, up);
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->mat, scale, scale, scale);
}

void EnemyVan_UpdateNormal__FP4Moby(Moby *moby)
{
    EnemyVan *v = moby->vars;
    Moby *player = g_cvPMoby;
    VEC3 look, goal, ahead;
    const Moby *obstacle;
    float yaw;
    int reaction, avoid, hit;

    yaw = ClankVehicle_GetYaw__FPC4Moby(player);
    v->yaw = Spring(&v->yawVel, v->yaw - yaw, 2.0f * (1.0f / 25.0f), 0.0f) + yaw;
    Vec3Copy(&goal, &moby->mat.pos);
    Vec3Copy(&ahead, &player->mat.pos);
    ahead.z += ClankVehicle_GetSpeed__FPC4Moby(player) * 25.0f;
    ahead.y = moby->mat.pos.y;
    reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &v->impulse, 0x57, 0);
    if (reaction == 4) {
        moby->timer = 12.0f;
        if (HasId(obstacle, 0x6428E17E))
            reaction = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &v->impulse, 0x80, 0);
        else
            VehicleObstacle_MakeValidPos__FP4VEC3(&goal);
    }
    avoid = 1;
    if (reaction == 0) {
        int blocked;

        Vec3Copy(&goal, &ahead);
        blocked = VehicleObstacle_ReactToObstacles__FP4VEC3PPC4MobyPC4VEC3UiT0(&goal, &obstacle, &v->impulse, 0x10, 0);
        if (blocked == 4) {
            if (HasId(obstacle, 0x6428E17E)) {
                VEC3 pos, before, delta;
                int section;

                VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&pos, &goal, &section, 0);
                before = pos;
                VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi(&pos, D_L26_00203B90.radius, section);
                Vec3Sub(&delta, &pos, &before);
                Vec3Add(&goal, &goal, &delta);
            } else {
                VehicleObstacle_MakeValidPos__FP4VEC3(&goal);
            }
        }
        avoid = blocked != 0;
    }
    VehicleEnemy_Update__FP4MobyP4VEC3PC4VEC3fbPC18VehicleEnemyConfig(moby, &look, &goal, v->yaw, avoid, &D_L26_002374D8);
    if (!v->onGround) {
        v->gravityVel -= 25.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        if (v->gravityVel < -25.0f * (1.0f / 25.0f))
            v->gravityVel = -25.0f * (1.0f / 25.0f);
    }
    v->velocity.y += v->gravityVel;
    EnemyVan_Ignore__FP4Mobyb(moby, 1);
    hit = Vehicle_UpdateCollision__FP4MobyPC13VehicleConfigPb(moby, &D_L26_00203B90, 0);
    EnemyVan_Ignore__FP4Mobyb(moby, 0);
    if (hit == 3) {
        moby->state = 2;
        moby->flags |= 0x20;
        return;
    }
    Orient(moby, &v->up, &look, 0.25f);
    VehicleEnemy_Moved__FP4Moby(moby);
    if (v->onGround) {
        moby->timer -= 1.0f;
        if (moby->timer <= 10.0f && moby->timer > 9.0f)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
        if (moby->timer <= 0.0f) {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                VEC3 pos;

                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &moby->mat, &D_L26_002374B0[i]);
                SnowmobileMine_Create__FP4MobyPC4VEC3(moby, &pos);
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.125f, 0, 1, 0.0f);
            moby->timer += MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 25.0f * VehicleEnemy_GetPauseTimeModifier__Fv();
        }
    }
    v->wasOnGround = v->onGround;
    Vec3Copy(&v->lastPos, &moby->mat.pos);
}
