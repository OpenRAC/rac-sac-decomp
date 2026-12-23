/* Begin__19ExpatState_Engaging -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the engaging state, makes the current position the navigation point
 * and enters the first substate.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatState_Engaging {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    int field_08;
    unsigned int substate;          /* 0x0C */
    unsigned char field_10;         /* 0x10 */
    unsigned char field_11;         /* 0x11 */
    unsigned char field_12;         /* 0x12 */
    VEC4 navPoint;                  /* 0x14 */
    int field_24;
    float field_28;                 /* 0x28 */
} ExpatState_Engaging;

typedef struct Navigate Navigate;

typedef struct ExpatData {
    char pad_00[0xB0];
    VEC4 field_B0;                  /* 0xB0 */
} ExpatData;

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    ExpatData *data;                /* 0x58 */
};

extern VEC4 D_L29_003BF058;

extern void SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(ExpatState_Engaging *self, Moby *moby,
                                                                     Navigate *navigate, const VEC4 *point);
extern void ChangeSubstate__19ExpatState_EngagingUi(ExpatState_Engaging *self, unsigned int substate);

void Begin__19ExpatState_Engaging(ExpatState_Engaging *self)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    ExpatData *data = moby->data;

    self->substate = 0;
    self->field_10 = 0;
    self->field_11 = 0;
    self->field_12 = 1;
    self->field_28 = 3.0f;
    SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &moby->pos);
    data->field_B0 = D_L29_003BF058;
    ChangeSubstate__19ExpatState_EngagingUi(self, 0);
}
