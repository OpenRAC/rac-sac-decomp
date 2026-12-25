/* Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a free Orbnauticus effect from the troupe, constructs it, and starts it for the
 * given moby with the given configuration. Nothing happens when the troupe is full.
 */

typedef struct Moby Moby;
typedef struct OrbnauticusConfig OrbnauticusConfig;

typedef struct Orbnauticus {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    const void *vtable;             /* 0x08 */
} Orbnauticus;

typedef struct ACTOR_Troupe {
    char pad_00[0x1C];
} ACTOR_Troupe;

extern ACTOR_Troupe D_L15_0039E398;
extern const char _vt$11Orbnauticus[];

extern Orbnauticus *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, ACTOR_Troupe *troupe, int count);
extern void Spawn__11OrbnauticusP4MobyPC17OrbnauticusConfig(Orbnauticus *self, Moby *moby, const OrbnauticusConfig *config);

/* The default constructor, run on memory the troupe hands out. */
static __inline__ Orbnauticus *Construct(Orbnauticus *self)
{
    if (self != 0) {
        self->field_00 = 0;
        self->field_04 = 0;
        self->vtable = _vt$11Orbnauticus;
    }
    return self;
}

void Orbnauticus_Spawn__FP4MobyPC17OrbnauticusConfig(Moby *moby, const OrbnauticusConfig *config)
{
    int emitted = 0;
    Orbnauticus *effect = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, &D_L15_0039E398, 1);

    if (emitted != 0) {
        Spawn__11OrbnauticusP4MobyPC17OrbnauticusConfig(Construct(effect), moby, config);
    }
}
