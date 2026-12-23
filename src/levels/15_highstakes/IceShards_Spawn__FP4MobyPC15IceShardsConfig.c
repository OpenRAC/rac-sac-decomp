/* IceShards_Spawn__FP4MobyPC15IceShardsConfig -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a free ice shards actor from the troupe, constructs it and starts it on
 * the given moby.
 */

typedef struct Moby Moby;
typedef struct IceShardsConfig IceShardsConfig;
typedef struct ACTOR_Troupe ACTOR_Troupe;

typedef struct IceShards {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0xC];
    unsigned char unk_18;           /* 0x18 */
    char pad_19[3];
    int timer;                      /* 0x1C */
} IceShards;

extern ACTOR_Troupe D_L15_0039DE18;
extern const char _vt$9IceShards[];
extern void *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, ACTOR_Troupe *troupe, int n);
extern void Spawn__9IceShardsP4MobyPC15IceShardsConfig(IceShards *self, Moby *owner, const IceShardsConfig *config);

/* Constructs an actor in the memory handed out by its troupe. */
static __inline__ IceShards *NewIceShards(void *memory)
{
    IceShards *self = memory;

    if (self != 0) {
        self->unk_00 = 0;
        self->vtable = _vt$9IceShards;
        self->unk_04 = 0;
        self->unk_18 = 0;
        self->timer = 0;
    }
    return self;
}

void IceShards_Spawn__FP4MobyPC15IceShardsConfig(Moby *owner, const IceShardsConfig *config)
{
    int count = 0;
    void *memory = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, &D_L15_0039DE18, 1);

    if (count != 0)
        Spawn__9IceShardsP4MobyPC15IceShardsConfig(NewIceShards(memory), owner, config);
}
