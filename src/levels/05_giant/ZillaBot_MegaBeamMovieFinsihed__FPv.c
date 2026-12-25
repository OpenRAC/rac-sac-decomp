/* ZillaBot_MegaBeamMovieFinsihed__FPv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the mega beam movie: the robot takes damage from the object it was aimed at, and
 * the player gets a help message. The results of the damage call and of the help call are
 * not used.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

struct Moby;

typedef struct ZillaBotParams {
    char pad_00[0x3C];
    struct Moby *beamTarget;        /* 0x3C */
} ZillaBotParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    ZillaBotParams *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct HelpMessage {
    const char *text;               /* 0x00 */
    int id;                         /* 0x04 */
    unsigned int flags;             /* 0x08 */
    unsigned char field_0C;         /* 0x0C */
    unsigned char field_0D;         /* 0x0D */
} HelpMessage;

extern Moby *D_L05_00203554;
extern const HelpMessage D_L05_002390A8;

extern int ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

static __inline__ void ShowHelp(const HelpMessage *help)
{
    HUDHELP_showHelp__FPCciUibT3(help->text, help->id, help->flags, help->field_0C != 0, help->field_0D != 0);
}

void ZillaBot_MegaBeamMovieFinsihed__FPv(void *context)
{
    Moby *self = D_L05_00203554;
    Moby *target = self->params->beamTarget;

    ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
        self, 40.0f, 3, 3, &target->matrix.pos, &target->matrix.forward, target);
    ShowHelp(&D_L05_002390A8);
}
