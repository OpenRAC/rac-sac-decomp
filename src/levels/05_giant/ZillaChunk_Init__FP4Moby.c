/* ZillaChunk_Init__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a chunk white and fully opaque.
 */

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long unk_A0_0 : 41; /* 0xA0 */
    unsigned long alpha : 8;
    unsigned long unk_A0_49 : 15;
} ApeObj;

typedef struct Moby {
    char pad_00[0x4C];
    ApeObj *object; /* 0x4C */
    char pad_50[0x1C];
    unsigned int color; /* 0x6C */
} Moby;

static __inline__ void SetAlpha(ApeObj *object, unsigned char alpha)
{
    object->alpha = alpha;
}

int ZillaChunk_Init__FP4Moby(Moby *self)
{
    self->color = 0xFFFFFFFF;
    if (self->object != 0) {
        SetAlpha(self->object, 255);
    }
    return 1;
}
