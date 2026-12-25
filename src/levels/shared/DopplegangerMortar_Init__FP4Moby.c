/* DopplegangerMortar_Init__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the content of the mortar and sets up the reticle that marks its target.
 */

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct MortarContent {
    int unk_00;
    const void *vtable; /* 0x04 */
    Reticle reticle; /* 0x08 */
    char pad_30[0x4C];
    unsigned int sound; /* 0x7C */
    float time; /* 0x80 */
} MortarContent;

typedef struct Moby {
    char pad_00[0x58];
    MortarContent *content; /* 0x58 */
} Moby;

extern const int _vt$25DopplegangerMortarContent[];
extern const int D_L19_002BA868[];

extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *reticle, int type, unsigned int a, unsigned int b, const void *params);

static __inline__ MortarContent *Construct(MortarContent *mem)
{
    if (mem != 0) {
        mem->vtable = _vt$25DopplegangerMortarContent;
    }
    return mem;
}

int DopplegangerMortar_Init__FP4Moby(Moby *self)
{
    MortarContent *content = Construct(self->content);

    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&content->reticle, 7, 61, 62, D_L19_002BA868);
    content->time = 0.0f;
    content->sound = 0;
    return 1;
}
