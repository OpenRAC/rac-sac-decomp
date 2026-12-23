/* BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a ball for one frame, then queues it for a full collision check when it needs one and
 * runs the check when the ball is among those served this frame.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct CollSurfaceInfo CollSurfaceInfo;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    unsigned char unk_01;           /* 0x01 */
    unsigned short id;              /* 0x02 */
    VEC3 velocity;                  /* 0x04 */
    char pad_10[0x14];
    float timer;                    /* 0x24 */
    char pad_28[0xC];
    float groundTimer;              /* 0x34 */
} BALLPHYSICS_Body;

typedef struct BodyQueue {
    unsigned short *items;          /* 0x00 */
    int unk_04;                     /* 0x04 */
    int mask;                       /* 0x08 */
    int capacity;                   /* 0x0C */
    int head;                       /* 0x10 */
    int count;                      /* 0x14 */
} BodyQueue;

typedef struct BALLPHYSICS_Dispatcher {
    BodyQueue queue;                /* 0x00 */
    char pad_18[0xC];
    int budget;                     /* 0x24 */
} BALLPHYSICS_Dispatcher;

typedef struct BALLPHYSICS_Config {
    float gravity;                  /* 0x00 */
} BALLPHYSICS_Config;

extern void func_L01_03D578(BALLPHYSICS_Body *body, VEC3 *position, const BALLPHYSICS_Config *config);
extern void func_L01_03D7C8(BALLPHYSICS_Body *body, VEC3 *position, CollSurfaceInfo *surface,
                            const BALLPHYSICS_Config *config, float fa, float fb);

static __inline__ unsigned char Push(BodyQueue *queue, const BALLPHYSICS_Body *body)
{
    int count = queue->count;

    if (count == queue->capacity)
        return 0;
    queue->items[(queue->head + count) & queue->mask] = body->id;
    queue->count = count + 1;
    return 1;
}

/* Tells whether the body is served this frame, or still fits in this frame's budget. */
static __inline__ unsigned char Dispatch(BALLPHYSICS_Dispatcher *self, const BALLPHYSICS_Body *body)
{
    int count = self->queue.count;
    int budget = self->budget;
    int head = self->queue.head;
    int end = head + (count < budget ? count : budget);
    int i;
    int mask = self->queue.mask;
    unsigned short *items = self->queue.items;

    for (i = head; i != end; i++) {
        if (items[i & mask] == body->id)
            return 1;
    }
    if (count < budget)
        return Push(&self->queue, body);
    return 0;
}

void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *position, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float fa, float fb)
{
    body->timer -= 1.0f;
    position->x += body->velocity.x;
    position->y = position->y + body->velocity.y + config->gravity * 0.5f;
    position->z += body->velocity.z;
    body->velocity.y += config->gravity;
    if ((body->flags & 0x15) == 0x10) {
        body->groundTimer -= 1.0f;
        func_L01_03D578(body, position, config);
    }
    if ((body->flags & 0x19) == 0) {
        if (Push(&dispatcher->queue, body))
            body->flags |= 8;
    }
    if ((body->flags & 0x19) == 8) {
        if (Dispatch(dispatcher, body))
            func_L01_03D7C8(body, position, surface, config, fa, fb);
    }
}
