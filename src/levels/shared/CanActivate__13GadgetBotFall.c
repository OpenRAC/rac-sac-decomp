/* CanActivate__13GadgetBotFall -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the bot has no floor right below it. While it is falling already, that
 * is no reason to start again. Its own collision is off for the test.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    unsigned short attributes;      /* 0x0C */
    char pad_0E[0xA];
} WorldGridTransientLink;

typedef struct BotState {
    int field_00;                   /* 0x00 */
    WorldGridTransientLink link;    /* 0x04 */
} BotState;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct State {
    char pad_00[4];
    struct StateMachine *machine;   /* 0x04 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *pos, float length, int mask, int ignoreMask);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int CanActivate__13GadgetBotFall(State *self)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;
    CollSurfaceInfo info;
    VEC3 from;
    float distance;
    int onFloor;

    state->link.attributes = GetCollisionAttributes(moby) | 0x1018;
    Copy(&from, &moby->pos);
    from.y += 0.265000015f;
    onFloor = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        &distance, &info, &from, 0.275f, 0x38, 0);
    return !onFloor || (distance - 0.275f > 0.1f && self->machine->current != self);
}
