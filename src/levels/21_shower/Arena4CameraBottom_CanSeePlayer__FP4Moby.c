/* Arena4CameraBottom_CanSeePlayer__FP4Moby -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the camera's flashlight reaches the player, with the camera's
 * own collision left out while the light is tested.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct ContentVtable {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;                    /* 0x12 */
    int (*setCollisionFilter)(void *self, int keep, int add);   /* 0x14 */
} ContentVtable;

typedef struct Content {
    int unk_00;
    ContentVtable *vtable;          /* 0x04 */
} Content;

typedef struct ClassInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} ClassInfo;

typedef struct MobyType {
    char pad_00[0x10];
    ClassInfo *info;                /* 0x10 */
} MobyType;

typedef struct CameraBottomState {
    char pad_00[0x8];
    struct Moby *top;               /* 0x08 */
    struct Flashlight *light;       /* 0x0C */
    VEC3 lightPos;                  /* 0x10 */
    char pad_1C[0x4];
    unsigned char lit;              /* 0x20 */
    char pad_21[0x7];
    float scroll;                   /* 0x28 */
} CameraBottomState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int Flashlight_Detect__FP10FlashlightPC4VEC3N21b(struct Flashlight *light, const VEC3 *from, const VEC3 *head, const VEC3 *feet, int flag);

static __inline__ Content *GetContent(Moby *moby)
{
    Content *content = 0;

    if (moby->type->info->flags & 0x4000)
        content = (Content *)moby->state;
    return content;
}

static __inline__ void SetCollisionFilter(Content *content, int keep, int add)
{
    content->vtable->setCollisionFilter((char *)content + content->vtable->delta, keep, add);
}

int Arena4CameraBottom_CanSeePlayer__FP4Moby(Moby *self)
{
    CameraBottomState *state = (CameraBottomState *)self->state;
    VEC3 head;
    VEC3 feet;
    Content *content;
    int seen;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &feet);
    head.x = feet.x;
    head.y = feet.y + 0.6f;
    head.z = feet.z;
    content = GetContent(state->top);
    SetCollisionFilter(content, -1, 8);
    seen = Flashlight_Detect__FP10FlashlightPC4VEC3N21b(state->light, &state->lightPos, &head, &feet, 0);
    SetCollisionFilter(content, ~8, 0);
    return seen;
}
