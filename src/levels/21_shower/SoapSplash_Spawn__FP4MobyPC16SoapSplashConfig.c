/* SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the splashes still attached to the moby, then starts a new one on it
 * with the given configuration.
 */

typedef struct Moby Moby;
typedef struct SoapSplashConfig SoapSplashConfig;

typedef struct SoapSplash {
    int unk_00;
    int unk_04;
    const void *vtbl;           /* 0x08 */
    char pad_0C[8];
    int active;                 /* 0x14 */
    Moby *moby;                 /* 0x18 */
    struct SoapSplash *next;    /* 0x1C */
} SoapSplash;

typedef struct SoapSplashList {
    SoapSplash *head;           /* 0x00 */
} SoapSplashList;

typedef struct SoapSplashBlock {
    struct SoapSplashBlock *next;   /* 0x00 */
    char pad_04[8];
    SoapSplashList *list;           /* 0x0C */
} SoapSplashBlock;

typedef struct SoapSplashTroupe {
    char pad_00[8];
    SoapSplashBlock *blocks;    /* 0x08 */
    char pad_0C[0x10];
} SoapSplashTroupe;

extern SoapSplashTroupe D_L21_003D52C8;
extern const char _vt$10SoapSplash[];

extern SoapSplash *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, SoapSplashTroupe *troupe, int count);
extern int DetachEffect__14EffectCallbackP4Moby(SoapSplash *self, Moby *moby);
extern void KillEffect__10SoapSplashP4Moby(SoapSplash *self, Moby *moby);
extern void Spawn__10SoapSplashP4MobyPC16SoapSplashConfig(SoapSplash *self, Moby *moby, const SoapSplashConfig *config);

static __inline__ SoapSplash *Construct(SoapSplash *self)
{
    if (self != 0) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtbl = _vt$10SoapSplash;
        self->active = 0;
    }
    return self;
}

void SoapSplash_Spawn__FP4MobyPC16SoapSplashConfig(Moby *moby, const SoapSplashConfig *config)
{
    SoapSplashBlock *block;
    SoapSplash *splash;
    SoapSplash *created;
    int ok;

    for (block = D_L21_003D52C8.blocks; block != 0; block = block->next) {
        for (splash = block->list->head; splash != 0; splash = splash->next) {
            if (splash->active != 0 && splash->moby == moby) {
                DetachEffect__14EffectCallbackP4Moby(splash, moby);
                KillEffect__10SoapSplashP4Moby(splash, moby);
            }
        }
    }
    ok = 0;
    created = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L21_003D52C8, 1);
    if (ok != 0) {
        Spawn__10SoapSplashP4MobyPC16SoapSplashConfig(Construct(created), moby, config);
    }
}
