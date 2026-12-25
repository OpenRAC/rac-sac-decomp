/* Begin__22StaticMidge_ReturnHome -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the turning angle and velocity and starts with its first substate.
 */

typedef struct ReturnHomeData {
    float angle;                    /* 0x00 */
    float velocity;                 /* 0x04 */
} ReturnHomeData;

typedef struct StateContext {
    char pad_00[0xC];
    ReturnHomeData *data;           /* 0x0C */
} StateContext;

typedef struct StaticMidge_ReturnHome {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_ReturnHome;

extern void ChangeSubstate__22StaticMidge_ReturnHomeUi(StaticMidge_ReturnHome *self, unsigned int substate);

void Begin__22StaticMidge_ReturnHome(StaticMidge_ReturnHome *self)
{
    ReturnHomeData *data = self->context->data;

    data->angle = 0.0f;
    data->velocity = 0.0f;
    ChangeSubstate__22StaticMidge_ReturnHomeUi(self, 0);
}
