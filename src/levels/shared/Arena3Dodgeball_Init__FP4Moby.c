/* Arena3Dodgeball_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the arena dodgeball's state in place and creates the group of
 * flat ribbons stored inside it.
 */
typedef struct RIBBON_Linear2DFlatGroup RIBBON_Linear2DFlatGroup;

typedef struct Arena3DodgeballContent {
    int unk_00;         /* 0x00 */
    void *vtable;       /* 0x04 */
    char pad_08[0x0C];  /* 0x08 */
    char ribbons[4];    /* 0x14 */
} Arena3DodgeballContent;

typedef struct Moby {
    char pad_00[0x58];
    Arena3DodgeballContent *state;  /* 0x58 */
} Moby;

extern char _vt$22Arena3DodgeballContent[];
extern int D_L14_00294A00;
extern char D_L14_002D3ED8[];

extern void RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(
    RIBBON_Linear2DFlatGroup *group, int count, const void *settings);

static __inline__ Arena3DodgeballContent *Construct(Arena3DodgeballContent *self)
{
    if (self != 0)
        self->vtable = _vt$22Arena3DodgeballContent;
    return self;
}

int Arena3Dodgeball_Init__FP4Moby(Moby *moby)
{
    Arena3DodgeballContent *content = Construct(moby->state);

    RIBBON_CreateLinear2DFlatRibbonGroup__FP24RIBBON_Linear2DFlatGroupiPC23RIBBON_Linear2DSettings(
        (RIBBON_Linear2DFlatGroup *)content->ribbons, D_L14_00294A00, D_L14_002D3ED8);
    return 1;
}
