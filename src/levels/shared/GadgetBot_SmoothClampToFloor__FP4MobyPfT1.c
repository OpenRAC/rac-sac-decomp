/* GadgetBot_SmoothClampToFloor__FP4MobyPfT1 -- 1288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a gadget bot smoothly to the height of the floor under it. Returns nonzero when the bot stands on
 * a usable floor; a steep or forbidden surface and a deep drop count as no floor. The distance down to the
 * floor is given back when the caller asks for it. Marks the bot when it walks on footprint ground, or
 * near the first pad of the fourth level. The tilt of the floor under the bot of the player is kept for
 * its drawing.
 *
 * The mark is set in two places and cleared in two places. The retail code holds each of the two
 * statements once; the choice of two saved registers counts the uses of two of each.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    void *solidMesh;                /* 0x0C */
    void *blocksPlayer;             /* 0x10 */
    void *blocksCamera;             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct GridLink {
    char pad_00[0xC];
    unsigned short attributes;      /* 0x0C */
} GridLink;

typedef struct GadgetBot {
    char pad_00[4];
    GridLink link;                  /* 0x04 */
    char pad_12[0x20A];
    unsigned int flags;             /* 0x21C */
} GadgetBot;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    GadgetBot *bot;                 /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    unsigned short type;            /* 0x0E */
    char pad_10[0x10];
} CollSurfaceInfo;

typedef struct CollisionSurfaceTypeDef {
    unsigned int name;              /* 0x00 */
    char pad_04[0xC];
} CollisionSurfaceTypeDef;

typedef struct FloorTilt {
    VEC3 right;                     /* 0x00 */
    VEC3 forward;                   /* 0x0C */
} FloorTilt;

typedef struct FallParams { float accel, decel, maxSpeed; } FallParams;
extern int G_levelId;
extern CollisionSurfaceTypeDef *G_collisionSurfaceTypeDefs;
extern FloorTilt D_L04_003D2680;
extern Moby *D_L04_00289A14;
extern const FallParams D_L04_002CCC50;
extern const VEC3 D_L04_00289BF8;
extern const float D_L04_00289C04;
extern float sqrtf(float x);
extern int GadgetBotController_GetActiveChallengeId__Fv(void);

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);

extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);

static __inline__ unsigned int GetCollisionFlags(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int kept = moby->flags & 0x1420;
    unsigned int open = kept | 1;
    unsigned int flags = kept | 0x81;

    if (form->solidMesh == 0)
        flags = open;
    if (form->blocksPlayer != 0)
        flags |= 0x100;
    if (form->blocksCamera != 0)
        flags |= 0x200;
    if (moby->type->category == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 1.0f / 1048576.0f)) {
        float scale = 1.0f / sqrtf(lengthSquared);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ void SetPrints(GadgetBot *bot, int on)
{
    if (on)
        bot->flags |= 1;
    else
        bot->flags &= ~1;
}

/* Whether a moby is the bot of the player. */
static __inline__ int IsPlayerBot(const Moby *moby)
{
    return moby == D_L04_00289A14;
}

int GadgetBot_SmoothClampToFloor__FP4MobyPfT1(Moby *moby, float *fallSpeed, float *distance)
{
    GadgetBot *bot = moby->bot;
    GridLink *link = &bot->link;
    CollSurfaceInfo surface;
    VEC3 probe;
    float drop;
    int found;

    link->attributes = GetCollisionFlags(moby) | 0x1018;
    Copy(&probe, &moby->pos);
    probe.y += 0.275f;
    found = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&drop, &surface, &probe, 100.0f, 0x38, 0);
    link->attributes = GetCollisionFlags(moby) | 0x1010;
    if (found) {
        if (distance)
            *distance = drop - 0.275f;
        if (drop > 0.525f)
            return 0;
        if (surface.normal.y <= 0.4f || (surface.flags & 1)) {
            if (distance)
                *distance = 10000.0f;
            return 0;
        }
        GU_AccelDescel__FPffT0fff(&moby->pos.y, probe.y - drop, fallSpeed, D_L04_002CCC50.accel, D_L04_002CCC50.decel, D_L04_002CCC50.maxSpeed);
        if (G_collisionSurfaceTypeDefs[surface.type].name == 0x02DAE1BE) {
            SetPrints(bot, 1);
        } else if (G_levelId == 4) {
            VEC3 offset;

            Sub(&offset, &moby->pos, &D_L04_00289BF8);
            if (GadgetBotController_GetActiveChallengeId__Fv() == 0 && LengthSquared(&offset) < D_L04_00289C04)
                SetPrints(bot, 1);
            else
                SetPrints(bot, 0);
        } else {
            SetPrints(bot, 0);
        }
        if (IsPlayerBot(moby)) {
            Cross(&D_L04_003D2680.forward, &D_L04_00289A14->right, &surface.normal);
            Normalize(&D_L04_003D2680.forward);
            Cross(&D_L04_003D2680.right, &surface.normal, &D_L04_003D2680.forward);
            Normalize(&D_L04_003D2680.right);
        }
    } else if (distance) {
        *distance = 1000.0f;
    }
    return found;
}
