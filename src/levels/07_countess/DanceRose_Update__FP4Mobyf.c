/* DanceRose_Update__FP4Mobyf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs the post-animation callback of the rose on the dancer it is linked to,
 * and keeps the callback that was there before.
 */

struct Moby;

typedef void (*PostAnimCallback)(struct Moby *moby);

typedef struct Animator {
    char pad_00[0xB0];
    PostAnimCallback post_anim;     /* 0xB0 */
} Animator;

typedef struct RoseParams {
    struct Moby *dancer;            /* 0x00 */
} RoseParams;

typedef struct RoseState {
    int type;                       /* 0x00 */
    PostAnimCallback prev_callback; /* 0x04 */
} RoseState;

typedef struct Moby {
    char pad_00[0x48];
    Animator *animator;             /* 0x48 */
    char pad_4C[0x8];
    RoseParams *params;             /* 0x54 */
    RoseState *state;               /* 0x58 */
} Moby;

extern PostAnimCallback D_L07_0025B148[];

void DanceRose_Update__FP4Mobyf(Moby *self, float dt)
{
    RoseState *state = self->state;
    Moby *dancer = self->params->dancer;
    PostAnimCallback callback = dancer->animator->post_anim;

    if (callback != 0 && callback != D_L07_0025B148[0] && callback != D_L07_0025B148[1]) {
        state->prev_callback = callback;
        dancer->animator->post_anim = D_L07_0025B148[state->type];
    }
}
