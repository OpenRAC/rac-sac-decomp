/* LightningStorm_Spawn__FP4MobyPC20LightningStormConfig -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a lightning storm from its troupe, constructs it and starts it on the
 * moby, unless a storm is active already.
 */

struct Moby;
struct ACTOR_Troupe;
struct LightningStormConfig;

typedef struct LightningStorm {
    struct LightningStorm *previous; /* 0x00 */
    struct LightningStorm *next;    /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0x6C - 0xC];
    int count;                      /* 0x6C */
} LightningStorm;

extern const char _vt$14LightningStorm[];
extern char D_L01_003B2CC8[];       /* actor troupe */
extern unsigned char D_L01_0026CD64; /* set while a storm is active */

extern LightningStorm *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, struct ACTOR_Troupe *troupe,
                                                      int count);
extern void Spawn__14LightningStormP4MobyPC20LightningStormConfig(
    LightningStorm *self, struct Moby *moby, const struct LightningStormConfig *config);

static __inline__ LightningStorm *Construct(LightningStorm *self)
{
    if (self != 0) {
        self->previous = 0;
        self->next = 0;
        self->vtable = _vt$14LightningStorm;
        self->count = 0;
    }
    return self;
}

void LightningStorm_Spawn__FP4MobyPC20LightningStormConfig(struct Moby *moby,
                                                           const struct LightningStormConfig *config)
{
    if (!D_L01_0026CD64) {
        int emitted = 0;
        LightningStorm *storm = ACTOR_Emit__FPiP12ACTOR_Troupei(
            &emitted, (struct ACTOR_Troupe *)D_L01_003B2CC8, 1);

        if (emitted) {
            Spawn__14LightningStormP4MobyPC20LightningStormConfig(Construct(storm), moby, config);
            D_L01_0026CD64 = 1;
        }
    }
}
