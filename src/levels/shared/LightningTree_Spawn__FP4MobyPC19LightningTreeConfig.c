/* LightningTree_Spawn__FP4MobyPC19LightningTreeConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a lightning tree from its troupe, constructs it and starts it on the moby.
 */

struct Moby;
struct ACTOR_Troupe;
struct LightningTreeConfig;

typedef struct LightningTree {
    struct LightningTree *previous; /* 0x00 */
    struct LightningTree *next;     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0x90 - 0xC];
    int count;                      /* 0x90 */
} LightningTree;

extern const char _vt$13LightningTree[];
extern char D_L01_003B2D60[];       /* actor troupe */

extern LightningTree *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, struct ACTOR_Troupe *troupe,
                                                      int count);
extern void Spawn__13LightningTreeP4MobyPC19LightningTreeConfig(
    LightningTree *self, struct Moby *moby, const struct LightningTreeConfig *config);

static __inline__ LightningTree *Construct(LightningTree *self)
{
    if (self != 0) {
        self->previous = 0;
        self->next = 0;
        self->vtable = _vt$13LightningTree;
        self->count = 0;
    }
    return self;
}

void LightningTree_Spawn__FP4MobyPC19LightningTreeConfig(struct Moby *moby,
                                                         const struct LightningTreeConfig *config)
{
    int emitted = 0;
    LightningTree *tree = ACTOR_Emit__FPiP12ACTOR_Troupei(
        &emitted, (struct ACTOR_Troupe *)D_L01_003B2D60, 1);

    if (emitted)
        Spawn__13LightningTreeP4MobyPC19LightningTreeConfig(Construct(tree), moby, config);
}
