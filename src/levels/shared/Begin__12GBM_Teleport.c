/* Begin__12GBM_Teleport -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the teleport: shrinks the bot to a tenth, lifts it by two units and
 * hides it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x4C - 0x40];
    void *object;               /* 0x4C */
    char pad_50[0x64 - 0x50];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct TeleportData {
    float time;                 /* 0x00 */
    float height;               /* 0x04 */
    float width;                /* 0x08 */
    int phase;                  /* 0x0C */
    float startY;               /* 0x10 */
} TeleportData;

typedef struct StateMachine {
    char pad_00[0x0C];
    TeleportData *data;              /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Teleport {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_Teleport;

extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Hide(Moby *moby)
{
    moby->flags |= 0x20;
    if (moby->object != 0) {
        SetVisible__6ApeObjbT1(moby->object, 0, 0);
    }
}

void Begin__12GBM_Teleport(GBM_Teleport *self)
{
    TeleportData *data = self->machine->data;
    Moby *moby;

    data->phase = 0;
    data->time = 0.0f;
    moby = self->machine->moby;
    Scale(&moby->forward, 0.1f);
    Scale(&moby->right, 0.1f);
    Scale(&moby->up, 0.1f);
    data->height = 0.1f;
    data->width = 0.1f;
    moby->pos.y += 2.0f;
    data->startY = moby->pos.y;
    Hide(self->machine->moby);
}
