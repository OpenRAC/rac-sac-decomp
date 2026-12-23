/* WalloperBurn_Spawn__FP4MobyPC18WalloperBurnConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a free burn effect from its troupe and starts it on a moby.
 */

typedef struct Moby Moby;
typedef struct WalloperBurnConfig WalloperBurnConfig;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct WalloperBurn {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    const void *vtable;         /* 0x08 */
    char pad_0C[0x0C];
    int unk_18;                 /* 0x18 */
} WalloperBurn;

extern ACTOR_Troupe D_L03_003DF3F0;
extern const char _vt$12WalloperBurn[];

extern WalloperBurn *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void Spawn__12WalloperBurnP4MobyPC18WalloperBurnConfig(WalloperBurn *self, Moby *moby, const WalloperBurnConfig *config);

static __inline__ WalloperBurn *Construct(WalloperBurn *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtable = _vt$12WalloperBurn;
        self->unk_18 = 0;
    }
    return self;
}

void WalloperBurn_Spawn__FP4MobyPC18WalloperBurnConfig(Moby *moby, const WalloperBurnConfig *config)
{
    int ok = 0;
    WalloperBurn *burn = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L03_003DF3F0, 1);

    if (ok != 0)
        Spawn__12WalloperBurnP4MobyPC18WalloperBurnConfig(Construct(burn), moby, config);
}
