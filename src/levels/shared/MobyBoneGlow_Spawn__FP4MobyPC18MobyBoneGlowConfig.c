/* MobyBoneGlow_Spawn__FP4MobyPC18MobyBoneGlowConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the bones of a moby glow: takes a new effect from the troupe and starts it.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
} Moby;

struct ACTOR_Troupe;
struct MobyBoneGlowConfig;

typedef struct MobyBoneGlow {
    void *previous;                 /* 0x00 */
    void *next;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0x54 - 0x0C];
    int active;                     /* 0x54 */
} MobyBoneGlow;

extern const char _vt$12MobyBoneGlow[];
extern struct ACTOR_Troupe D_L03_003DEF18;

extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, struct ACTOR_Troupe *troupe, int wanted);
extern void Spawn__12MobyBoneGlowP4MobyPC18MobyBoneGlowConfig(MobyBoneGlow *self, Moby *moby,
    const struct MobyBoneGlowConfig *config);

static __inline__ MobyBoneGlow *Construct(MobyBoneGlow *self)
{
    if (self != 0) {
        self->previous = 0;
        self->next = 0;
        self->vtable = _vt$12MobyBoneGlow;
        self->active = 0;
    }
    return self;
}

void MobyBoneGlow_Spawn__FP4MobyPC18MobyBoneGlowConfig(Moby *moby,
    const struct MobyBoneGlowConfig *config)
{
    int count = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L03_003DEF18, 1);

    if (count != 0) {
        Spawn__12MobyBoneGlowP4MobyPC18MobyBoneGlowConfig(Construct(memory), moby, config);
    }
}
