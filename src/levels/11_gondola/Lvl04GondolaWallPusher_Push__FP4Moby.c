/* Lvl04GondolaWallPusher_Push__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the player out of the first wall trigger that contains them and records
 * whether a push happened.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    unsigned int frame;       /* 0x00 */
    unsigned char didPush;    /* 0x04 */
} WallPusherState;

typedef struct {
    void *walls[4];           /* 0x00 */
} WallPusherParams;

extern Moby *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(void *trigger, float *x, float *z);

void Lvl04GondolaWallPusher_Push__FP4Moby(Moby *self)
{
    WallPusherState *state = (WallPusherState *)self->state;
    WallPusherParams *params = (WallPusherParams *)self->params;
    Moby *player = g_pActivePlayer;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (params->walls[i] != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->walls[i], &player->pos)) {
            TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->walls[i], &player->pos.x, &player->pos.z);
            state->didPush = 1;
            return;
        }
    }
    state->didPush = 0;
}
