/* Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the timed button game over to another object. Its axes are normalized first; then
 * the game starts on it, or switches to it when the active object is ready for that.
 * Returns true when the object has become the active one.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;         /* 0x00 */
    VEC4 up;            /* 0x10 */
    VEC4 forward;       /* 0x20 */
    VEC4 pos;           /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;
typedef struct TimedButtonControllerSectionInfo TimedButtonControllerSectionInfo;
typedef struct SectionInput SectionInput;

typedef struct CardGameVars {
    Moby *active;       /* 0x00 */
} CardGameVars;

struct Moby {
    MATRIX4 matrix;
    char pad_40[5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    CardGameVars *vars; /* 0x58 */
};

extern Moby *D_L15_0025A1F4;

extern float sqrtf(float x);
extern unsigned char TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *moby, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char count);
extern void TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(
    Moby *moby, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char count, float delay);

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 1.0f / 1048576.0f)) {
        float length = sqrtf(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ int IsReadyToSwitch(const Moby *moby)
{
    return moby->mode == 6;
}

unsigned char Lvl05CardGameController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
    Moby *moby, const TimedButtonControllerSectionInfo *info, const SectionInput *input, unsigned char count)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;

    Normalize(&moby->matrix.forward);
    Normalize(&moby->matrix.right);
    Normalize(&moby->matrix.up);
    if (vars->active != 0) {
        if (!IsReadyToSwitch(vars->active))
            return 0;
        if (TimedButtonController_SwitchActiveController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(
                moby, info, input, count))
            vars->active = moby;
        else
            return 0;
    } else {
        vars->active = moby;
        TimedButtonController_Start__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUcf(
            moby, info, input, count, 0.0f);
    }
    return 1;
}
