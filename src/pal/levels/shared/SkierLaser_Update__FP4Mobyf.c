/* SkierLaser_Update__FP4Mobyf -- 1996 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a skier's laser bolt along its direction, carrying a fading share of
 * the shooting vehicle's motion, hurts what the bolt touches and draws it as a
 * card turned to the camera until its life runs out.
 * Before drawing, the retail code also stores the position of the bolt's tail,
 * which is never read; the stores are kept.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} __attribute__((aligned(16))) VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MobyCollision {
    unsigned char primCount; /* 0x0 */
    char pad_1[3];
    void *prims;             /* 0x4 */
} MobyCollision;

typedef struct MobyForm {
    char pad_0[0x10];
    MobyCollision *collision; /* 0x10 */
    char pad_14[0x20];
} MobyForm;

struct Moby;

typedef int (*DamageFunc)(struct Moby *moby, int kind, int strength, float damage, const VEC3 *pos,
                          const VEC3 *dir, struct Moby *source);

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;     /* 0x04 */
    char pad_8[0x18];
    DamageFunc onDamage; /* 0x20 */
    char pad_24[0xC];
    unsigned int id;     /* 0x30 */
} MobyType;

typedef struct SkierLaserState {
    struct Moby *owner;   /* 0x00 */
    struct Moby *vehicle; /* 0x04 */
    float offset[3];      /* 0x08 */
    float speed;          /* 0x14 */
} SkierLaserState;

typedef struct Moby {
    char pad_0[0x20];
    VEC3 direction;         /* 0x20 */
    VEC3 pos;               /* 0x30 */
    MobyType *type;         /* 0x40 */
    unsigned char form;     /* 0x44 */
    char pad_45[0x13];
    SkierLaserState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;     /* 0x64 */
    char pad_68[0x8];
    float life;             /* 0x70 */
} Moby;

typedef struct SkierVehicle {
    char pad_0[0x44];
    float velocity[3]; /* 0x44 */
} SkierVehicle;

typedef struct CollSurfaceInfo {
    char pad_0[0x10];
    Moby *moby; /* 0x10 */
    int kind;   /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct SkillPointTempData {
    char pad_0[9];
    unsigned char friendlyHits; /* 0x9 */
    char pad_A[3];
    unsigned char skiersLeft;   /* 0xD */
} SkillPointTempData;

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const char D_L08_002237A0[];
extern unsigned int D_L08_00322480;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern int rand(void);
extern SkierVehicle *SkierLaser_GetVehicle__FP4Moby(Moby *moby);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section,
                                                                    Moby **moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(
    Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags,
    int category);
extern int SkierLaser_VehicleExpectsFriendlyFire__FP4Moby(Moby *moby);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    float *hit, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, const void *prims, int count,
    const Moby *matrix);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void Skier_PlaySound__FPC4VEC310SkierSound(const VEC3 *pos, int sound);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
    float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b,
    const Moby *ignore, unsigned int c, unsigned int d);
extern int ClankHoverBoat_IsHydrofoiling__FP4Moby(Moby *moby);
extern float VehicleEnemy_GetDamageModifier__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
    const void *context, const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

#define HOVER_BOAT_ID 0x85FDADD9
#define SHOW_HELP(text, id)                                      \
    do {                                                         \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)
#define TWO_PI 6.28318548f

/* Moves a value towards its target as a critically damped spring; step is the
 * frequency times the frame time. */
static __inline__ void Approach(float *value, const float *target, float *speed, float step, float decay) {
    float tx = target[0];
    float ty = target[1];
    float tz = target[2];
    float dx = value[0] - tx;
    float dy = value[1] - ty;
    float dz = value[2] - tz;
    float distance = sqrtf(dx * dx + dy * dy + dz * dz);
    float kept = (*speed + distance * step) * decay;
    float left = kept + distance * decay;

    *speed = kept - left * step;
    if (left <= 0.0f) {
        *speed = 0.0f;
        value[0] = tx;
        value[1] = ty;
        value[2] = tz;
    } else {
        float scale = left / distance;
        value[0] = tx + dx * scale;
        value[1] = ty + dy * scale;
        value[2] = tz + dz * scale;
    }
}

static __inline__ void AddOffset(VEC3 *v, const float *offset) {
    v->x += offset[0];
    v->y += offset[1];
    v->z += offset[2];
}

static __inline__ VEC3 *AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale) {
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
    return out;
}

static __inline__ unsigned char RandomChance(float chance) {
    if (!((float)rand() * 4.65661287e-10f <= chance)) {
        return 0;
    }
    return 1;
}

/* Finds where a sphere touches a moby's collision shape; returns that point. */
static __inline__ VEC3 *IntersectSphere(float *depth, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius,
                                      const Moby *moby) {
    const MobyCollision *collision = moby->type->forms[moby->form].collision;

    MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
        depth, point, normal, center, radius, collision->prims, collision->primCount, moby);
    return point;
}

/* Shows and sounds the bolt's impact. */
static __inline__ void Explode(const VEC3 *pos) {
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(2, pos);
    if (G_levelId == 8) {
        Skier_PlaySound__FPC4VEC310SkierSound(pos, 1);
    }
}

/* Angle of a direction on the screen. */
static __inline__ float GetScreenAngle(float dx, float dy, float dz, const MATRIX4 *camera) {
    float rightX = camera->m[0][0];
    float rightY = camera->m[0][1];
    float rightZ = camera->m[0][2];
    float upX = camera->m[1][0];
    float upY = camera->m[1][1];
    float upZ = camera->m[1][2];
    float lengthSq = dx * dx + dy * dy + dz * dz;
    float x;
    float y;

    if (lengthSq < 1.00000011e-06f) {
        x = 1.0f;
        y = 0.0f;
    } else {
        float scale = -1.0f / sqrtf(lengthSq);
        x = scale * (dx * rightX + dy * rightY + dz * rightZ);
        y = scale * (dx * upX + dy * upY + dz * upZ);
    }
    return atan2f(y, x);
}

static __inline__ float WrapAngle(float angle) {
    float half = angle >= 0.0f ? 3.14159274f : -3.14159274f;
    float turns;

    angle += half;
    turns = angle / TWO_PI;
    turns = (float)(int)turns * TWO_PI;
    angle -= turns;
    return angle - half;
}

void SkierLaser_Update__FP4Mobyf(Moby *self, float dt) {
    SkierLaserState *state = self->state;
    CollSurfaceInfo surface;
    VEC3 from;
    Moby *found[5];
    VEC3 hitPos;
    VEC3 normal;
    VEC3 center;
    int section;
    float depth;
    float distance;
    float angle;
    Moby *target;
    int count;
    int i;

    if (state->vehicle != 0) {
        if ((state->vehicle->flags & 0xF) != 1) {
            state->vehicle = 0;
        } else {
            Approach(state->offset, SkierLaser_GetVehicle__FP4Moby(state->vehicle)->velocity, &state->speed,
                     30.0f * (1.0f / 25.0f), 0.36787945f);
        }
    }
    AddOffset(&self->pos, state->offset);

    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&from, &self->pos, &section, 0);
    target = 0;
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 5, &from, 0.5f,
                                                                                          0x29, 1, 2, 1);
    for (i = 0; i < count; i++) {
        if (found[i] != state->owner && SkierLaser_VehicleExpectsFriendlyFire__FP4Moby(found[i])) {
            if (G_levelId == 8) {
                if (g_skillPointTempData.skiersLeft > 0 && g_skillPointTempData.skiersLeft < 0x40) {
                    g_skillPointTempData.friendlyHits++;
                }
            }
            if (!HUDHELP_IsHelpShowing__Fv() && RandomChance(0.105572812f)) {
                SHOW_HELP(D_L08_002237A0, -0x181);
            }
            target = found[i];
            break;
        }
    }

    if (target != 0) {
        if (target->type->onDamage != 0) {
            target->type->onDamage(target, 1, 2, 10.0f, &self->pos, &self->direction, self);
        }
        Explode(IntersectSphere(&depth, &hitPos, &normal, &from, 0.5f, target));
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
            &distance, &surface, &from, &self->direction, 10.0f * (1.0f / 25.0f), 0x28, 0, state->owner, 1 << section, 0)) {
        target = 0;
        if (surface.kind == 2) {
            target = surface.moby;
        }
        if (!(target != 0 && target->type->id == HOVER_BOAT_ID && ClankHoverBoat_IsHydrofoiling__FP4Moby(surface.moby))) {
            Explode(AddScaled(&hitPos, &self->pos, &self->direction, distance));
            if (target != 0) {
                DamageFunc onDamage = target->type->onDamage;

                if (onDamage != 0) {
                    onDamage(target, 1, 2, VehicleEnemy_GetDamageModifier__Fv() * 10.0f, &self->pos,
                             &self->direction, self);
                }
            }
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
    }

    AddScaled(&self->pos, &self->pos, &self->direction, 10.0f * (1.0f / 25.0f));
    AddScaled(&hitPos, &self->pos, &self->direction, -1.0f);
    AddScaled(&center, &self->pos, &self->direction, -0.5f);
    angle = WrapAngle(GetScreenAngle(self->direction.x, self->direction.y, self->direction.z,
                                     g_cam_HasBeenUpdated ? &g_cam_worldMat : 0));
    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(
        0, &center, D_L08_00322480, 0.5f, 0.0500000007f, 0xFFFFFFFF, angle, 0, 1.0f, 0.0f, 1.0f, 0.0f);
    self->life -= 1.0f;
    if (self->life <= 0.0f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
