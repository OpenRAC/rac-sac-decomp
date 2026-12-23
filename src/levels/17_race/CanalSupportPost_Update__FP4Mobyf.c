/* CanalSupportPost_Update__FP4Mobyf -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the support post again while its track section is out of reach or whole,
 * and counts the posts passed unbroken toward the skill point.
 */

typedef struct Moby Moby;

typedef struct SupportPostState {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} SupportPostState;

typedef struct ApeObj ApeObj;

typedef struct SkillPointTempData {
    char pad_00[0xA];
    unsigned char unk_0A;           /* 0x0A */
    char pad_0B[3];
    unsigned char unk_0E;           /* 0x0E */
} SkillPointTempData;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    SupportPostState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x13];
    unsigned char group;            /* 0x7B */
};

extern SkillPointTempData g_skillPointTempData;
extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);

static __inline__ void Show(Moby *self)
{
    self->flags &= ~0x20;
    if (self->object != 0) {
        SetVisible__6ApeObjbT1(self->object, 1, 0);
    }
}

void CanalSupportPost_Update__FP4Mobyf(Moby *self, float dt)
{
    SupportPostState *state = self->state;
    int collidable = VehicleSection_IsGroupCollidable__Fi(self->group);

    if (self->mode == 1 && !collidable) {
        Show(self);
        state->flags &= ~8;
        self->mode = 0;
    }
    if (collidable && self->mode == 0) {
        Show(self);
    }
    if (g_skillPointTempData.unk_0E > 0 && g_skillPointTempData.unk_0E < 0x40) {
        if (self->mode == 0 && collidable) {
            self->mode = 2;
        }
        if (self->mode == 2 && !collidable) {
            if (g_skillPointTempData.unk_0A == 0) {
                g_skillPointTempData.unk_0E = 0x80;
            }
            self->mode = 0;
        }
    }
}
