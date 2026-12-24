/* __6PLAYER -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a player: every embedded orientation starts as the identity and the
 * two legs are set up the same way.
 */

typedef struct QUAT {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} QUAT;

typedef struct Leg {
    char pad_000[0x104];
    QUAT unk_104;                   /* 0x104 */
    char pad_114[0x24];
    QUAT unk_138;                   /* 0x138 */
    char pad_148[0x24];
    QUAT unk_16C;                   /* 0x16C */
    char pad_17C[0x10];
} Leg;

typedef struct PLAYER {
    char pad_000[0x418];
    QUAT unk_418;                   /* 0x418 */
    char pad_428[0x10];
    QUAT unk_438;                   /* 0x438 */
    QUAT unk_448;                   /* 0x448 */
    char pad_458[0x18];
    QUAT unk_470;                   /* 0x470 */
    char pad_480[0x24];
    QUAT unk_4A4;                   /* 0x4A4 */
    char pad_4B4[0xBC];
    int unk_570;                    /* 0x570 */
    char pad_574[0x108];
    QUAT unk_67C;                   /* 0x67C */
    char pad_68C[0xEC];
    Leg legs[2];                    /* 0x778 */
} PLAYER;

static __inline__ void SetIdentity(QUAT *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ void ConstructLeg(Leg *leg)
{
    SetIdentity(&leg->unk_104);
    SetIdentity(&leg->unk_138);
    SetIdentity(&leg->unk_16C);
}

static __inline__ void ConstructLegs(Leg *leg)
{
    int i;

    for (i = 1; i != -1; i--) {
        ConstructLeg(leg);
        leg++;
    }
}

PLAYER *__6PLAYER(PLAYER *self)
{
    SetIdentity(&self->unk_418);
    SetIdentity(&self->unk_438);
    SetIdentity(&self->unk_448);
    SetIdentity(&self->unk_470);
    SetIdentity(&self->unk_4A4);
    self->unk_570 = 0;
    SetIdentity(&self->unk_67C);
    ConstructLegs(self->legs);
    return self;
}
