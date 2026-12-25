/* ThermOpticTarget_GetTitleID__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the title text of the target's alien code. The first code captured
 * trades places with code 1 of level 1.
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

typedef struct CodeText {
    int title;                              /* 0x00 */
    int desc;                               /* 0x04 */
} CodeText;

extern CodeText D_L01_002ADF38[][4];
extern int GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int ThermOpticTarget_GetTitleID__FP4Moby(Moby *self)
{
    TargetState *state = self->state;
    TargetProps *props = self->props;
    int firstLevel = GLOBAL_GetFlag__FUiUc(0xCD, 0xFF);
    int firstCode = GLOBAL_GetFlag__FUiUc(0xCE, 0xFF);

    if (state->levelId == firstLevel && props->codeIndex == firstCode)
        return D_L01_002ADF38[1][0].title;
    if (state->levelId == 1 && props->codeIndex == 1)
        return D_L01_002ADF38[firstLevel][firstCode - 1].title;
    return D_L01_002ADF38[state->levelId][props->codeIndex - 1].title;
}
