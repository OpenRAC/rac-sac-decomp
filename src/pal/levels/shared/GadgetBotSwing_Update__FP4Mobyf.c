/* GadgetBotSwing_Update__FP4Mobyf -- 792 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows whether the swing is usable, lets the player or another gadget bot
 * grab it, and makes it available again some time after it is released.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Trigger Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x8];
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    char pad_58[0xC];
    int flags;                  /* 0x64 */
    char pad_68[0x4];
    unsigned int color;         /* 0x6C */
    float timer;                /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;         /* 0x3C */
} MobyType;

typedef struct SwingParams {
    Trigger *trigger;           /* 0x00 */
    Moby *widget;               /* 0x04 */
    Moby *swinger;              /* 0x08 */
    Moby *controller;           /* 0x0C */
    unsigned char friendly;     /* 0x10 */
    unsigned char phase;        /* 0x11 */
    unsigned char activated;    /* 0x12 */
} SwingParams;

extern int GadgetBotWidgetShared_IsWidget__FP4Moby(Moby *moby);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern int GadgetBot_PlayerIsStacked__Fv(void);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, int a, int b, int c);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int GadgetBot_Swing__FP4MobyT0(Moby *swing, Moby *bot);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_IsSwinging__FP4Moby(Moby *bot);
extern MobyType *GadgetBot_GetType__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

static __inline__ unsigned char IsPresent(const Moby *moby)
{
    return moby->flags & 1;
}

void GadgetBotSwing_Update__FP4Mobyf(Moby *self, float dt)
{
    SwingParams *params = self->params;

    if (params->widget != 0) {
        if ((GadgetBotWidgetShared_IsWidget__FP4Moby(params->widget) &&
             GadgetBotWidgetShared_IsActive__FP4Moby(params->widget)) ||
            !(params->widget->flags & 1)) {
            if (!params->activated) {
                self->flags &= ~0x800;
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x28ABF1B8, 0x0CC1195D, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                params->activated = 1;
            }
            if (params->friendly)
                self->color = MU_LerpColor__FUiUif(self->color, 0xFF0000FF, 0.05f);
            else
                self->color = MU_LerpColor__FUiUif(self->color, 0xFF00FF00, 0.05f);
        } else {
            self->color = 0xFF555555;
            self->flags |= 0x800;
            return;
        }
    }

    if (self->mode == 0) {
        Moby *controller = params->controller;

        if (!GadgetBot_PlayerIsStacked__Fv() &&
            GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger) &&
            (controller == 0 || (controller->phase == params->phase && controller->mode != 1))) {
            HUD_PromptShow__FiPcN21i(1, GetStr__Fi(0x7AA), 0, 0, 0);
            if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x20) {
                if (GadgetBot_Swing__FP4MobyT0(self, 0)) {
                    params->swinger = GadgetBot_GetPlayer__Fv();
                    self->phase = 0;
                    self->mode = 1;
                }
            }
        }
    } else if (self->mode == 1) {
        if (self->phase == 0 && params->swinger != GadgetBot_GetPlayer__Fv())
            self->phase = GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger);
        if (!GadgetBot_IsSwinging__FP4Moby(params->swinger)) {
            self->timer = 0.0f;
            self->mode = self->phase ? 0 : 2;
        }
    } else if (self->mode == 2) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 3.0f || GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->trigger)) {
            self->mode = 0;
        } else {
            MobyType *type = GadgetBot_GetType__Fv();
            Moby *bot = type->mobys;
            unsigned int i;

            for (i = 0; i < type->count; i++, bot++) {
                if (bot != GadgetBot_GetPlayer__Fv() && IsPresent(bot) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &bot->pos) &&
                    GadgetBot_Swing__FP4MobyT0(self, bot)) {
                    params->swinger = bot;
                    self->mode = 1;
                    self->phase = 0;
                    return;
                }
            }
        }
    }
}
