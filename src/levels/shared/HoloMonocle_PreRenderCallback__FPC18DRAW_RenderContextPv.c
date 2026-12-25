/* HoloMonocle_PreRenderCallback__FPC18DRAW_RenderContextPv -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the aimed point of the monocle's target and queues the drawing of the
 * monocle's display. The result of the registration is dropped.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MonocleState {
    char pad_00[0xC];
    struct Moby *target;            /* 0x0C */
    VEC3 targetPos;                 /* 0x10 */
} MonocleState;

typedef struct Moby {
    char pad_00[0x58];
    MonocleState *state;            /* 0x58 */
} Moby;

struct DRAW_RenderContext;
struct tCALLBACKQUEUE_DATA;

extern struct tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender;

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int towardsCamera, int useDefaultHeight);
extern void HoloMonocle_MeatAndPotatoes__FPv(void *data);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(struct tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);

void HoloMonocle_PreRenderCallback__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data)
{
    Moby *self = data;
    MonocleState *state = self->state;

    if (state->target != 0) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, &state->targetPos, 1, 1);
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePostRender, HoloMonocle_MeatAndPotatoes__FPv, self);
    }
}
