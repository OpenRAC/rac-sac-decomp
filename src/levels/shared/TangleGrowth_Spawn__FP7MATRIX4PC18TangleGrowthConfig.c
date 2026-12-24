/* TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a growth from the actor list, constructs it and spawns it at the given
 * matrix; nothing happens when the list is full.
 */

struct MATRIX4;
struct TangleGrowthConfig;
struct ACTOR_Troupe;

typedef struct TangleGrowth {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const void *vtable;             /* 0x08 */
    char pad_0C[0x4C];
    int unk_58;                     /* 0x58 */
} TangleGrowth;

extern struct ACTOR_Troupe D_L01_003B31E8;
extern const char _vt$12TangleGrowth[];
extern TangleGrowth *ACTOR_Emit__FPiP12ACTOR_Troupei(int *emitted, struct ACTOR_Troupe *troupe, int count);
extern void Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig(TangleGrowth *self, struct MATRIX4 *matrix,
                                                                 const struct TangleGrowthConfig *config);

static __inline__ TangleGrowth *Construct(TangleGrowth *self)
{
    if (self) {
        self->unk_00 = 0;
        self->unk_04 = 0;
        self->vtable = _vt$12TangleGrowth;
        self->unk_58 = 0;
    }
    return self;
}

void TangleGrowth_Spawn__FP7MATRIX4PC18TangleGrowthConfig(struct MATRIX4 *matrix,
                                                          const struct TangleGrowthConfig *config)
{
    int emitted = 0;
    TangleGrowth *growth = ACTOR_Emit__FPiP12ACTOR_Troupei(&emitted, &D_L01_003B31E8, 1);

    if (emitted) {
        Spawn__12TangleGrowthP7MATRIX4PC18TangleGrowthConfig(Construct(growth), matrix, config);
    }
}
