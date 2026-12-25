/* SecurityConsoleController_Init__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the first state of the controller. When the game goes on from continue point
 * 4, the guards are put at the end of their paths and the controller starts as
 * finished; otherwise the door is closed and the controller waits.
 */

typedef struct Moby Moby;

typedef struct ControllerLinks {
    char pad_00[0x0C];
    Moby *guardGroup;               /* 0x0C */
    Moby *alertGuard;               /* 0x10 */
    char pad_14[0x04];
    Moby *door;                     /* 0x18 */
} ControllerLinks;

typedef struct DoorParams {
    char pad_00[0x25];
    unsigned char open;             /* 0x25 */
} DoorParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x0D];
    union {
        ControllerLinks *links;
        DoorParams *door;
        Moby **guards;
    } params;                       /* 0x54 */
};

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *level, unsigned char *index);
extern void CasinoGuard_EndPath__FP4Moby(Moby *guard);
extern void CasinoGuard_EndAlertPath__FP4Moby(Moby *guard);

int SecurityConsoleController_Init__FP4Moby(Moby *self)
{
    ControllerLinks *links = self->params.links;
    MATRIX4 matrix;
    unsigned char index;

    if (LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(&matrix, 0, &index) && index == 4) {
        int i = links->guardGroup->mode;

        while (i > 0) {
            Moby **guard;

            i--;
            guard = &links->guardGroup->params.guards[i];
            CasinoGuard_EndPath__FP4Moby(*guard);
        }
        CasinoGuard_EndAlertPath__FP4Moby(links->alertGuard);
        self->mode = 0;
        self->phase = 4;
        return 1;
    }
    links->door->params.door->open = 0;
    self->mode = 1;
    self->phase = 0;
    return 1;
}
