/* __8AglLight -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a light: clears its flag and counts, takes the next load-balancing
 * slot and constructs its four vector arrays. The element constructor does
 * nothing, so the four construction loops only count, as they do in the retail code.
 */

typedef struct AglGlobals {
    char pad_00[0xB8];
    unsigned char lightSlots;               /* 0xB8 */
} AglGlobals;

typedef struct ApeLoadBalanceCnt {
    unsigned char slot;                     /* 0x00 */
} ApeLoadBalanceCnt;

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct AglLight {
    unsigned char enabled : 1;              /* 0x00 */
    ApeLoadBalanceCnt balance;              /* 0x01 */
    unsigned char count;                    /* 0x02 */
    unsigned char lockedCount;              /* 0x03 */
    int field_04;                           /* 0x04 */
    char pad_08[0x38];
    AVec4 colours[4];                       /* 0x40 */
    AVec4 directions[4];                    /* 0x80 */
    AVec4 positions[4];                     /* 0xC0 */
    AVec4 attenuations[4];                  /* 0x100 */
} AglLight;

extern AglGlobals gaglGlobals;
extern ApeLoadBalanceCnt *__t17ApeLoadBalanceCnt1Z8AglLight(ApeLoadBalanceCnt *self);

static __inline__ AVec4 *ConstructVec4(AVec4 *self)
{
    return self;
}

static __inline__ void ConstructVectors(AVec4 *vectors)
{
    int n;

    for (n = 3; n != -1; n--) {
        ConstructVec4(vectors);
        vectors++;
    }
}

static __inline__ void WrapSlot(ApeLoadBalanceCnt *self, unsigned char count)
{
    if (count > 1) {
        int slot = self->slot;

        self->slot = slot % count;
    } else {
        self->slot = 0;
    }
}

AglLight *__8AglLight(AglLight *self)
{
    self->enabled = 0;
    __t17ApeLoadBalanceCnt1Z8AglLight(&self->balance);
    self->count = 0;
    self->lockedCount = 0;
    self->field_04 = 0;
    ConstructVectors(self->colours);
    ConstructVectors(self->directions);
    ConstructVectors(self->positions);
    ConstructVectors(self->attenuations);
    WrapSlot(&self->balance, gaglGlobals.lightSlots);
    return self;
}
