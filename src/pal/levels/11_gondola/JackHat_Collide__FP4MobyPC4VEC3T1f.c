/* JackHat_Collide__FP4MobyPC4VEC3T1f -- 1280 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tests the flight of the thrown hat against the world. Hitting its target
 * damages it and destroys the hat; any other surface makes the hat bounce
 * off in a spray of sparks. Returns whether something was hit.
 */

typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x10];
    int (*damage)(Moby *moby, int a, int b, const VEC3 *pos, const VEC4 *dir, Moby *source, float amount); /* 0x10 */
} MobyFuncs;

typedef struct {
    char pad_00[0x10];
    MobyFuncs *funcs;     /* 0x10 */
    char pad_14[0x1C];
    unsigned int nameHash; /* 0x30 */
} MobyType;

typedef struct {
    char pad_00[0x54];
    Moby *target;    /* 0x54 */
    Moby *thrower;   /* 0x58 */
    char pad_5C[0x1C];
    VEC3 velocity;   /* 0x78 */
    char pad_84[0x10];
    int ignoreTicks; /* 0x94 */
} JackHatState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;            /* 0x30 */
    char pad_3C[4];
    MobyType *type;      /* 0x40 */
    char pad_44[0x14];
    JackHatState *state; /* 0x58 */
};

typedef struct {
    VEC3 normal; /* 0x00 */
    char pad_0C[4];
    Moby *moby;  /* 0x10 */
    int type;    /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct {
    char pad_00[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct {
    char pad_00[0xA];
    unsigned char hits;     /* 0x0A */
    char pad_0B[3];
    unsigned char progress; /* 0x0E */
} HatChallenge;

typedef struct {
    VEC3 forward; /* 0x00 */
    VEC3 left;    /* 0x0C */
    VEC3 up;      /* 0x18 */
    VEC3 pos;     /* 0x24 */
    float unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
    float unk_40;
    float unk_44;
    void *config; /* 0x48 */
} SPARK_WedgeEmitter;

extern PLAYER *g_pActivePlayer;
extern HatChallenge D_L11_003339A0;
extern float D_L11_00284E48;
extern int D_L11_00284E44;
extern float D_L11_002C5AA4;
extern char D_L11_002C5AC0[];
extern const char D_L11_002C1860[]; /* "qw_jack_allowed_hit" */
extern int G_levelId;
extern const VEC3 G_UpVector;
extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(float *hit, VEC3 *point, CollSurfaceInfo *info, const VEC3 *center, float radius, int a, int b, Moby *ignore);
extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1(VEC3 *out, const VEC3 *dir, const VEC3 *normal);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int id, const SPARK_WedgeEmitter *emitter, int count, float a, float b);
extern int JackHat_Bounce__FP4MobyPC4VEC2(Moby *self, const VEC2 *dir);
extern void JackHat_Move__FP4MobyPC4VEC3T1b(Moby *self, const VEC3 *pos, const VEC3 *velocity, int b);

#define SHOW_HELP(text, id)                                              \
    do {                                                                 \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);        \
    } while (0)

static __inline__ float *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return (float *)g_cam_worldMat;
    }
    return 0;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void PointAlong(VEC3 *out, const VEC3 *from, const VEC3 *dir, float t)
{
    float x = dir->x * t;
    float y = dir->y * t;
    float z = dir->z * t;
    float px = from->x + x;
    float py = from->y + y;
    float pz = from->z + z;

    out->x = px;
    out->y = py;
    out->z = pz;
}

int JackHat_Collide__FP4MobyPC4VEC3T1f(Moby *self, const VEC3 *center, const VEC3 *dir, float length)
{
    Moby *ignore = 0;
    const VEC3 *pos = &self->pos;
    JackHatState *state = self->state;
    Moby *target;
    float hit;
    CollSurfaceInfo info;
    VEC3 point;
    VEC4 vec;

    if (--state->ignoreTicks > 0) {
        ignore = state->thrower;
    }
    if (!MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&hit, &info, pos, dir, length, 0x28, 0, ignore, 0, 0)) {
        if (!MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby(&hit, &point, &info, center, 0.6f, 0x28, 0, ignore)) {
            return 0;
        }
    } else {
        PointAlong(&point, pos, dir, hit);
    }

    target = state->target;
    if (target == 0) {
        target = g_pActivePlayer->moby;
    }
    if (target == info.moby) {
        vec.x = dir->x;
        vec.y = dir->y;
        vec.z = dir->z;
        vec.w = 1.0f;
        info.moby->type->funcs->damage(info.moby, 1, 2, &self->pos, &vec, self, D_L11_00284E48);
        if (G_levelId != 10 && !LevelMusic_IsVOPlayingOrQueued__Fv()) {
            SHOW_HELP(D_L11_002C1860, -0x122);
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 1;
    }
    if (D_L11_003339A0.progress > 0 && D_L11_003339A0.progress < 0x40 && info.type == 2 && info.moby->type->nameHash == 0xFBD8CFB5) {
        if (++D_L11_003339A0.hits > 2) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1B, 0xFF, 0);
            D_L11_003339A0.progress = 0x40;
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 1;
    }

    if (Dot(&info.normal, &G_UpVector) > 0.9f) {
        float *cam = CamMatrix();
        VEC2 offset;

        offset.x = self->pos.x - cam[12];
        offset.y = self->pos.z - cam[14];
        if (offset.x * cam[0] + offset.y * cam[2] < 0.0f) {
            Cross((VEC3 *)&vec, (VEC3 *)&cam[8], &G_UpVector);
        } else {
            Cross((VEC3 *)&vec, &G_UpVector, (VEC3 *)&CamMatrix()[8]);
        }
        vec.y = -dir->y;
    } else {
        VEC_ReflectAndInvert__FP4VEC3PC4VEC3T1((VEC3 *)&vec, dir, &info.normal);
    }

    {
        VEC2 flat;
        SPARK_WedgeEmitter sparks;

        sparks.config = D_L11_002C5AC0;
        sparks.forward.x = vec.x;
        sparks.forward.y = vec.y;
        sparks.forward.z = vec.z;
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&sparks.up, &sparks.left, &sparks.forward);
        sparks.pos.x = point.x;
        sparks.pos.y = point.y;
        sparks.pos.z = point.z;
        sparks.unk_30 = 0.0f;
        sparks.unk_34 = 0.5f;
        sparks.unk_44 = 1.0f;
        sparks.unk_38 = 0.52359879f;
        sparks.unk_3C = 0.52359879f;
        sparks.unk_40 = D_L11_002C5AA4;
        EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L11_00284E44, &sparks, 0x1E, 0.0f, 0.0f);

        flat.x = vec.x;
        flat.y = vec.z;
        if (JackHat_Bounce__FP4MobyPC4VEC2(self, &flat)) {
            JackHat_Move__FP4MobyPC4VEC3T1b(self, pos, &state->velocity, 1);
        }
    }
    return 1;
}
