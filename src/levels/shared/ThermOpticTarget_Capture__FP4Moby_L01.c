/* ThermOpticTarget_Capture__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the alien code as found, remembers the first one captured and asks
 * for an automatic save. The result of that request is not used.
 */

typedef struct TargetProps {
    unsigned char codeIndex;                /* 0x00 */
    int levelId;                            /* 0x04 */
} TargetProps;

typedef struct TargetState {
    int levelId;                            /* 0x00 */
    float halfWidth;                        /* 0x04 */
    float halfHeight;                       /* 0x08 */
    unsigned char captured;                 /* 0x0C */
    unsigned int material;                  /* 0x10 */
} TargetState;

typedef struct Moby {
    char pad_00[0x54];
    TargetProps *props;                     /* 0x54 */
    TargetState *state;                     /* 0x58 */
} Moby;

extern int G_levelId;
extern void GLOBALVARS_SetAlienCodeAsFound__FUiUi(unsigned int level, unsigned int code);
extern int GLOBALVARS_CheckAllAlienCodeBeenFound__Fv(void);
extern void GLOBAL_SetFlag__FUiUcUc(unsigned int id, unsigned char value, unsigned char mask);
extern int GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);
extern int MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

void ThermOpticTarget_Capture__FP4Moby(Moby *self)
{
    TargetProps *props = self->props;
    TargetState *state = self->state;
    int firstLevel;
    int firstCode;

    GLOBALVARS_SetAlienCodeAsFound__FUiUi(state->levelId, props->codeIndex);
    if (GLOBALVARS_CheckAllAlienCodeBeenFound__Fv())
        GLOBAL_SetFlag__FUiUcUc(0x47, 1, 0xFF);
    firstLevel = GLOBAL_GetFlag__FUiUc(0xCD, 0xFF);
    firstCode = GLOBAL_GetFlag__FUiUc(0xCE, 0xFF);
    if (firstLevel == 0 && firstCode == 0) {
        GLOBAL_SetFlag__FUiUcUc(0xCD, state->levelId, 0xFF);
        GLOBAL_SetFlag__FUiUcUc(0xCE, props->codeIndex, 0xFF);
    }
    MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
    state->captured = 1;
}
