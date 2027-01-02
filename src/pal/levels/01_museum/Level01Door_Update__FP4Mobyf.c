/* Level01Door_Update__FP4Mobyf -- 2732 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Opens the museum door while the player stands in its trigger, closes it
 * again afterwards, and draws two lights on each side of both door panels:
 * green when the door is unlocked, red when it is locked.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX4 {
    VEC3 left; float lw;
    VEC3 up; float uw;
    VEC3 at; float aw;
    VEC3 pos; float pw;
} MATRIX4;

typedef struct SoundHandle { int data[2]; } SoundHandle;
struct Trigger;
struct TriggerPC;
struct ApeObj;

enum { DOOR_CLOSED, DOOR_OPEN, DOOR_OPENING, DOOR_CLOSING };

typedef struct DoorParams {
    const struct TriggerPC *trigger;    /* 0x00 */
    const struct Trigger *area;         /* 0x04 */
    const struct Trigger *area2;        /* 0x08 */
} DoorParams;

typedef struct DoorLights {
    char pad00[8];
    VEC3 door;                          /* 0x08 */
    VEC3 other;                         /* 0x14 */
} DoorLights;

typedef struct DoorState {
    char pad00[8];
    float opening;                      /* 0x08 */
    float speed;                        /* 0x0C */
    float accel;                        /* 0x10 */
    struct Moby *other;                 /* 0x14 */
    const DoorLights *lights;           /* 0x18 */
} DoorState;

typedef struct Moby {
    MATRIX4 mat;
    char pad40[5];
    unsigned char unlocked;             /* 0x45 */
    unsigned char phase;                /* 0x46 */
    char pad47[5];
    struct ApeObj *object;              /* 0x4C */
    char pad50[4];
    DoorParams *params;                 /* 0x54 */
    DoorState *state;                   /* 0x58 */
    char pad5C[8];
    int flags;                          /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad00[0x30];
    VEC3 pos;                           /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const SoundHandle D_L01_003AFF00;
extern unsigned int D_L01_003B1F14;

extern float sqrtf(float x);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const struct Trigger *trigger);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct TriggerPC *trigger, const VEC3 *point);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int texture, float width, float height, unsigned int color, int blend, float angle, int b);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);
extern void Level01Door_StartOpening__FP4Moby(Moby *moby);
extern void Level01Door_StartClosing__FP4Moby(Moby *moby);
extern void Level01Door_Move__FP4Mobyf(Moby *moby, float speed);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

static __inline__ const MATRIX4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Mad(VEC3 *out, const VEC3 *a, const VEC3 *dir, float k)
{
    out->x = a->x + dir->x * k;
    out->y = a->y + dir->y * k;
    out->z = a->z + dir->z * k;
}

static __inline__ void Vec3Scale(VEC3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Vec3SetLength(VEC3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len2 < 9.5367431640625e-07f))
        Vec3Scale(v, length / sqrtf(len2));
}

/* Draws one light, moved a little towards the camera. */
static __inline__ void DrawLight(const VEC3 *pos, unsigned int color)
{
    const MATRIX4 *cam = CamMatrix();

    if (cam == 0) {
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(pos, D_L01_003B1F14, 0.5f, 0.5f, color, 50, 0.0f, 0);
    } else {
        VEC3 offset;
        VEC3 front;

        Vec3Sub(&offset, &cam->pos, pos);
        Vec3SetLength(&offset, 0.2f);
        Vec3Add(&front, pos, &offset);
        DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&front, D_L01_003B1F14, 0.5f, 0.5f, color, 50, 0.0f, 0);
    }
}

/* Draws the lights on both faces of a door panel. */
static __inline__ void DrawPanelLights(const Moby *panel, const VEC3 *place, unsigned int color)
{
    VEC3 pos;
    VEC3 middle;

    Vec3Mad(&middle, &panel->mat.pos, &panel->mat.left, place->x);
    Vec3Mad(&middle, &middle, &panel->mat.up, place->y);
    Vec3Mad(&pos, &middle, &panel->mat.at, place->z);
    DrawLight(&pos, color);
    Vec3Mad(&pos, &middle, &panel->mat.at, -place->z);
    DrawLight(&pos, color);
}

static __inline__ unsigned int LightColor(const Moby *door)
{
    return door->unlocked == 1 ? 0xFF00FF00 : 0xFF0000FF;
}

void Level01Door_Update__FP4Mobyf(Moby *moby, float dt)
{
    DoorParams *params = moby->params;
    DoorState *state = moby->state;
    unsigned int color;

    if (!GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->area)
        && (params->area2 == 0 || !GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->area2))) {
        moby->flags |= 0x20;
        state->other->flags |= 0x20;
        return;
    }
    moby->flags &= ~0x20;
    state->other->flags &= ~0x20;

    if (moby->unlocked == 1) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            if (moby->phase == DOOR_CLOSED || moby->phase == DOOR_CLOSING)
                Level01Door_StartOpening__FP4Moby(moby);
        } else if (moby->phase == DOOR_OPEN || moby->phase == DOOR_OPENING) {
            Level01Door_StartClosing__FP4Moby(moby);
        }
    }

    switch (moby->phase) {
    case DOOR_CLOSING:
        SpringTo(&state->speed, &state->accel, -4.0f * (1.0f / 25.0f), 7.0f * (1.0f / 25.0f), 0.79188955f);
        Level01Door_Move__FP4Mobyf(moby, state->speed);
        if (state->opening <= 0.0f) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003AFF00, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->phase = DOOR_CLOSED;
            state->accel = 0.0f;
            state->speed = 0.0f;
        }
        break;
    case DOOR_OPENING:
        SpringTo(&state->speed, &state->accel, 4.0f * (1.0f / 25.0f), 7.0f * (1.0f / 25.0f), 0.79188955f);
        Level01Door_Move__FP4Mobyf(moby, state->speed);
        if (state->opening >= 3.0f) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003AFF00, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            moby->phase = DOOR_OPEN;
            state->accel = 0.0f;
            state->speed = 0.0f;
        }
        break;
    }

    color = LightColor(moby);
    DrawPanelLights(moby, &state->lights->door, color);
    DrawPanelLights(state->other, &state->lights->other, color);
    if (state->other->object != 0)
        SetVisible__6ApeObjbT1(state->other->object, 1, 0);
}
