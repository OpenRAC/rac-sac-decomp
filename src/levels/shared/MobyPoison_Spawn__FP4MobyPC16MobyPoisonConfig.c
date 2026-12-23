/* MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Poisons a moby, unless its flags forbid it: takes a new effect from the troupe
 * and starts it.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

struct ACTOR_Troupe;
struct MobyPoisonConfig;

typedef struct MobyPoison {
    void *previous;                 /* 0x00 */
    void *next;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0x24 - 0x0C];
    int active;                     /* 0x24 */
} MobyPoison;

extern const char _vt$10MobyPoison[];
extern struct ACTOR_Troupe D_L03_003DF380;

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, struct ACTOR_Troupe *troupe, int wanted);
extern void Spawn__10MobyPoisonP4MobyPC16MobyPoisonConfig(MobyPoison *self, Moby *moby,
    const struct MobyPoisonConfig *config);

static __inline__ MobyPoison *Construct(MobyPoison *self)
{
    if (self != 0) {
        self->previous = 0;
        self->next = 0;
        self->vtable = _vt$10MobyPoison;
        self->active = 0;
    }
    return self;
}

void MobyPoison_Spawn__FP4MobyPC16MobyPoisonConfig(Moby *moby,
    const struct MobyPoisonConfig *config)
{
    if (!(moby->flags & 0x4000)) {
        int count = 0;
        void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L03_003DF380, 1);

        if (count != 0) {
            Spawn__10MobyPoisonP4MobyPC16MobyPoisonConfig(Construct(memory), moby, config);
        }
    }
}
