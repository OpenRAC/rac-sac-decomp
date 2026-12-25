/* Begin__20BoltThief_ReturnHome -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the return home: clears the state's data and enters its first step.
 */

typedef struct ReturnHomeData {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    unsigned int substate;      /* 0x08 */
} ReturnHomeData;

typedef struct StateContext {
    char pad_00[0xC];
    ReturnHomeData *data;       /* 0x0C */
} StateContext;

typedef struct BoltThief_ReturnHome {
    int unk_00;
    StateContext *context;      /* 0x04 */
} BoltThief_ReturnHome;

extern void ChangeSubstate__20BoltThief_ReturnHomeUi(BoltThief_ReturnHome *self, unsigned int substate);

void Begin__20BoltThief_ReturnHome(BoltThief_ReturnHome *self)
{
    ReturnHomeData *data = self->context->data;

    data->unk_00 = 0;
    data->unk_04 = 0;
    ChangeSubstate__20BoltThief_ReturnHomeUi(self, 0);
}
