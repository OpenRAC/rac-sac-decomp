/* OperaController_GetDesiredVerse__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the verse the opera should be in: the current one while its music
 * is being stepped, the following one when the music is at step 0.
 */

typedef struct ControllerState {
    char pad_00[0xC];
    unsigned int musicStep;         /* 0x0C */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;         /* 0x58 */
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *instance;                 /* 0x0C */
} MobyType;

extern MobyType *D_L18_00214200;
extern int D_L18_00214204;

int OperaController_GetDesiredVerse__Fv(void)
{
    int verse;

    if (D_L18_00214200->instance->state->musicStep == 0)
        verse = D_L18_00214204 + 1;
    else
        verse = D_L18_00214204;
    return verse;
}
