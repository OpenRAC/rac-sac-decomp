/* Begin__21HenchbotCarnival_Idle -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the idle state: blends to the idle animation, starting it at a
 * random time.
 */

struct Moby;

typedef struct HenchbotCarnivalContent {
    char pad_00[0x10];
    struct Moby *moby;                      /* 0x10 */
} HenchbotCarnivalContent;

typedef struct HenchbotCarnival_Idle {
    int unk_00;
    HenchbotCarnivalContent *content;   /* 0x04 */
} HenchbotCarnival_Idle;

extern int rand(void);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const struct Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend,
    int restart, int loop, float start);

void Begin__21HenchbotCarnival_Idle(HenchbotCarnival_Idle *self)
{
    struct Moby *moby = self->content->moby;
    float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 0);

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 2, 0.2f, 0, 1, duration * ((float)rand() * 4.656613e-10f));
}
