/* Begin__11Expat_Snipe -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sniping state in its first substate and resets the aim rotation.
 */

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct ExpatData {
    char pad_00[0xB0];
    QUAT aim;                       /* 0xB0 */
} ExpatData;

typedef struct Moby {
    char pad_00[0x58];
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Expat_Snipe {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    int field_0C;                   /* 0x0C */
    unsigned char field_10;         /* 0x10 */
    unsigned char cooldown;         /* 0x11 */
} Expat_Snipe;

extern const QUAT D_L29_003BF058;
extern void ChangeSubstate__11Expat_SnipeUi(Expat_Snipe *self, unsigned int substate);

void Begin__11Expat_Snipe(Expat_Snipe *self)
{
    ExpatData *data = self->machine->moby->data;

    self->field_0C = 0;
    self->cooldown = 0;
    ChangeSubstate__11Expat_SnipeUi(self, 3);
    data->aim = D_L29_003BF058;
}
