/* CanActivate__20BoltThief_LookAround -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the thief may stop and look around: it is calm, its timer has
 * run out and nothing else keeps it busy.
 */

typedef struct BoltThiefParams {
    char pad_00[0x3D];
    unsigned char unk_3D;             /* +0x3D */
} BoltThiefParams;

typedef struct BoltThiefContent {
    char pad_00[0x54];
    int unk_54;                       /* +0x54 */
} BoltThiefContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;               /* +0x45 */
    char pad_46[0xE];
    BoltThiefParams *params;          /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_LookAround {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
    char pad_08[8];
    float unk_10;                     /* +0x10 */
    float unk_14;                     /* +0x14 */
} BoltThief_LookAround;

static __inline__ int IsFree(const Moby *moby)
{
    return moby->content->unk_54 == 0;
}

long long CanActivate__20BoltThief_LookAround(const BoltThief_LookAround *self)
{
    Moby *moby = self->machine->moby;
    long long result = 0;

    if (!moby->params->unk_3D && (moby->mode == 1 || moby->mode == 2) &&
        self->unk_10 > self->unk_14)
        result = IsFree(moby);
    return result;
}
