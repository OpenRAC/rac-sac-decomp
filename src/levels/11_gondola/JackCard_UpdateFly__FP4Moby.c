/* JackCard_UpdateFly__FP4Moby -- 1116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flies a thrown card along its curve, and straight on once the curve is over. Every sixth frame,
 * on the card's own frame, the way covered since the last test is checked: the card hurts the
 * player, or sticks a static card where it hit something else.
 *
 * Two tests are worked out and never read, and the compiler removes them: whether the card stands
 * upright after its turn, and whether it hit an upright surface of a moby. The first leaves the
 * order in which the period of six frames is loaded, the second a copy of the moby that was hit.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

extern float sqrtf(float x);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    float f0C;                              /* 0x0C */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

typedef struct Cubic3D {
    VEC4 c[3];
} Cubic3D;

typedef struct CardFlyState {
    char pad_00[0x18];
    Cubic3D curve;                          /* 0x18 */
    VEC3 velocity;                          /* 0x48 */
    float rate;                             /* 0x54 */
    VEC3 last;                              /* 0x58 */
    unsigned char slot;                     /* 0x64 */
} CardFlyState;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern u32 g_frameCount;
extern const Moby *D_L11_00284D88;
extern float D_L11_00284D8C;
extern const char D_L11_002C1860[];
extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3 *out, const Cubic3D *cubic, float t);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *atHint, const VEC3 *leftHint);

extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit,
    CollSurfaceInfo *info, const VEC3 *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, u32 c, u32 d);

extern int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(PLAYER *player, float damage,
    int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int flag);

extern int LevelMusic_IsVOPlayingOrQueued__Fv(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, u32 duration, int a, int b);
extern void JackCard_EmitStaticCard__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.5367431640625e-07f)
        return 0.0f;
    length = Sqrt(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Add(VEC3 *v, const VEC3 *b)
{
    v->x += b->x;
    v->y += b->y;
    v->z += b->z;
}

static __inline__ float RandomUpTo(float limit)
{
    return (float)rand() * 4.656612873077392578125e-10f * limit;
}

static __inline__ int HitMoby(const CollSurfaceInfo *info)
{
    return info->type == 2;
}

/* A card sticks to everything but another card. */
static __inline__ int CanStick(const CollSurfaceInfo *info)
{
    int stick = 0;

    if (!HitMoby(info) || info->moby->type->id != 0x28130DD7)
        stick = 1;
    return (unsigned char)stick;
}

static __inline__ int IsPlayer(const Moby *moby)
{
    return g_pActivePlayer->moby == moby;
}

static __inline__ int IsUpright(const VEC3 *up)
{
    return up->y >= 0.5f && up->y <= 1.0f;
}

void JackCard_UpdateFly__FP4Moby(Moby *self)
{
    CardFlyState *state = self->state;
    VEC3 *pos;
    VEC4 from;
    VEC3 dir;
    CollSurfaceInfo info;
    float hit;
    float length;
    u32 period;
    int upright;

    CopyVec4(&from, &self->matrix.pos);
    self->timer += state->rate;
    if (self->timer >= 1.3f) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }
    pos = POS(self);
    if (self->timer >= 1.0f)
        Add(pos, &state->velocity);
    else
        MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(pos, &state->curve, self->timer);
    Sub3(UP(self), POS(self), (VEC3 *)&from);
    Normalize(UP(self));
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3N22(LEFT(self), FORWARD(self), UP(self), FORWARD(self), LEFT(self));
    period = 6;
    upright = IsUpright(UP(self));
    if (g_frameCount % period == state->slot) {
        Sub3(&dir, pos, &state->last);
        length = Normalize(&dir);
        if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(
                &hit, &info, &state->last, &dir, length, 0x28, 0, D_L11_00284D88, 0, 0)) {
            if (IsPlayer(info.moby)) {
                PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(g_pActivePlayer,
                    D_L11_00284D8C, 1, 2, &from, &self->matrix.up, self, 0);
                if (!LevelMusic_IsVOPlayingOrQueued__Fv())
                    HUDHELP_showHelp__FPCciUibT3(D_L11_002C1860, -0x122, 0xFFFFFFFF, 0, 0);
            } else {
                int hitUpright = info.moby != 0 && IsUpright(&info.normal);

                if (CanStick(&info)) {
                    AddScaled(POS(self), &state->last, &dir, hit - RandomUpTo(0.1f));
                    JackCard_EmitStaticCard__FP4Moby(self);
                }
            }
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            Copy3(&state->last, pos);
        }
    }
}
