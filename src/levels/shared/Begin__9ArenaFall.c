/* Begin__9ArenaFall -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a fall: clears the speed and progress and blends to the falling
 * animation.
 */

typedef struct AnimData {
    int anim;
} AnimData;

typedef struct FallConfig {
    AnimData *fallAnim;         /* 0x00 */
    unsigned int landAnim;      /* 0x04 */
    float gravity;              /* 0x08 */
    float maxSpeed;             /* 0x0C */
} FallConfig;

typedef struct FallData {
    float speed;                /* 0x00 */
    int landed;                 /* 0x04 */
    unsigned char done;         /* 0x08 */
} FallData;

typedef struct BehaviorContext {
    char pad_00[0xC];
    FallData *data;             /* 0x0C */
} BehaviorContext;

typedef struct ArenaFall {
    char pad_00[0x4];
    BehaviorContext *context;   /* 0x04 */
    char pad_08[0x8];
    FallConfig *config;         /* 0x10 */
} ArenaFall;

extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaFall *self, const AnimData *anim, int restart, int loop, float time);

void Begin__9ArenaFall(ArenaFall *self)
{
    FallData *data = self->context->data;

    data->speed = 0.0f;
    data->landed = 0;
    data->done = 0;
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->fallAnim, 0, 1, 0.0f);
}
