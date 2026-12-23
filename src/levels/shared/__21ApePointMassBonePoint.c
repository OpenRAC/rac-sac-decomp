/* __21ApePointMassBonePoint -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a point bound to a bone: the plain point with its default mass and
 * speed limits first, then an empty bone binding.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec3 {
    u128 xyzw;                          /* 0x00 */
} AVec3;

typedef struct ApePointMassBonePoint {
    AVec3 velocity;                     /* 0x00 */
    char pad_10[0x10];
    AVec3 position;                     /* 0x20 */
    AVec3 saved;                        /* 0x30 */
    AVec3 previous;                     /* 0x40 */
    unsigned char unk_50;               /* 0x50 */
    unsigned char unk_51;               /* 0x51 */
    unsigned char locked;               /* 0x52 */
    float unk_54;                       /* 0x54 */
    float unk_58;                       /* 0x58 */
    float unk_5C;                       /* 0x5C */
    char pad_60[0x4];
    const void *vtable;                 /* 0x64 */
    char pad_68[0x8];
    void *obj;                          /* 0x70 */
    int boneIndex;                      /* 0x74 */
    char pad_78[0x8];
    AVec3 offset;                       /* 0x80 */
    void *bone;                         /* 0x90 */
} ApePointMassBonePoint;

extern const char _vt$17ApePointMassPoint[];
extern const char _vt$21ApePointMassBonePoint[];
extern AVec3 _10AVec3Const$ZERO;

static __inline__ void InitPoint(ApePointMassBonePoint *self)
{
    self->vtable = _vt$17ApePointMassPoint;
    self->velocity = _10AVec3Const$ZERO;
    self->position = _10AVec3Const$ZERO;
    self->saved = _10AVec3Const$ZERO;
    self->previous = _10AVec3Const$ZERO;
    self->unk_50 = 0;
    self->unk_51 = 0;
    self->locked = 0;
    self->unk_54 = 3.0f;
    self->unk_58 = 10.0f;
    self->unk_5C = 1.0f;
}

ApePointMassBonePoint *__21ApePointMassBonePoint(ApePointMassBonePoint *self)
{
    InitPoint(self);
    self->vtable = _vt$21ApePointMassBonePoint;
    self->obj = 0;
    self->boneIndex = -1;
    self->offset = _10AVec3Const$ZERO;
    self->bone = 0;
    return self;
}
