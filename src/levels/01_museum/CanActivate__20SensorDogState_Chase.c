/* CanActivate__20SensorDogState_Chase -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The sensor dog gives chase when the player is not hidden and its target
 * stands inside the dog's trigger.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Trigger Trigger;

typedef struct SensorDogParams {
    char pad_00[0x58];
    const Trigger *trigger;                 /* 0x58 */
} SensorDogParams;

typedef struct Moby {
    char pad_00[0x54];
    SensorDogParams *params;                /* 0x54 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateContext;

typedef struct SensorDogState_Chase {
    int unk_00;
    StateContext *context;                  /* 0x04 */
} SensorDogState_Chase;

typedef struct PLAYER {
    char pad_000[0x268];
    int flags;                              /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

/* The engine's one-byte truth value. */
typedef struct Bool { unsigned char value; } Bool;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

static __inline__ int IsHidden(const PLAYER *player)
{
    return (player->flags >> 1) & 1;
}

Bool CanActivate__20SensorDogState_Chase(SensorDogState_Chase *self)
{
    SensorDogParams *params = self->context->moby->params;
    Bool inside;

    inside.value = !IsHidden(g_pActivePlayer) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, ENEMYTARGET_GetTargetPos__FUi(0));
    return inside;
}
