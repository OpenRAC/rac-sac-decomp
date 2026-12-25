/* Update__4Waitf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts one more frame of the wait and keeps the kingpin circling.
 */

struct Moby;
struct VEC3;

typedef struct WaitData {
    int frames;   /* 0x0 */
    int duration; /* 0x4 */
} WaitData;

typedef struct StateContext {
    char pad_00[0xC];
    WaitData *data;    /* 0x0C */
    struct Moby *moby; /* 0x10 */
} StateContext;

typedef struct Wait {
    char pad_00[4];
    StateContext *context; /* 0x4 */
} Wait;

extern void KlunkKingpin_CircleStrafe__FP4MobyP4VEC3(struct Moby *moby, struct VEC3 *target);

void Update__4Waitf(Wait *self, float dt)
{
    StateContext *context = self->context;
    WaitData *data = context->data;
    struct Moby *moby = context->moby;

    data->frames++;
    KlunkKingpin_CircleStrafe__FP4MobyP4VEC3(moby, 0);
}
