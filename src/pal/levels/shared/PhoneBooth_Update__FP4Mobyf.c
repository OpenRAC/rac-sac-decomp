/* PhoneBooth_Update__FP4Mobyf -- 564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers the vendor prompt while the player stands in front of the booth and opens
 * it when the prompt is accepted; afterwards runs the booth's transitions.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PhoneBoothState {
    char pad_00[0x4C];
    unsigned char unk_4C;     /* 0x4C */
    unsigned char checkAlert; /* 0x4D */
} PhoneBoothState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward; /* 0x20 */
    char pad_2C[4];
    VEC3 pos; /* 0x30 */
    char pad_3C[9];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    PhoneBoothState *state; /* 0x58 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x44];
    int current; /* 0x44 */
} GadgetState;

typedef struct State {
    char pad_00[0x6C];
} State;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos; /* 0x030 */
    char pad_03C[0x538];
    GadgetState *gadgets; /* 0x574 */
    char pad_578[0x540];
    State *state; /* 0xAB8 */
    char pad_ABC[0xD0];
    State stateB8C; /* 0xB8C */
    State stateBF8; /* 0xBF8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float D_L01_003B0A88;
extern const char D_L01_002A9008[];
extern unsigned char D_L01_0026C71C;

extern int Alert_IsPlayerEngaged__Fv(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_PromptResetAndInit__Fb(int value);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int type, char *a, char *b, char *c, int d);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void PhoneBooth_UpdateTransistions__FP4Moby(Moby *self);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

/* Clears the prompt left over from its previous use, once. */
#define RESET_PROMPT_ONCE()                \
    do {                                   \
        if (D_L01_0026C71C) {              \
            HUD_PromptResetAndInit__Fb(0); \
            D_L01_0026C71C = 0;            \
        }                                  \
    } while (0)

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float DotVec3(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void PhoneBooth_Update__FP4Mobyf(Moby *self, float dt)
{
    PhoneBoothState *state = self->state;
    VEC3 toPlayer;
    float distSq;
    float facing;

    SubVec3(&toPlayer, &g_pActivePlayer->pos, &self->pos);
    distSq = DotVec3(&toPlayer, &toPlayer);
    facing = DotVec3(&toPlayer, &self->forward);
    if (self->mode == 0 && g_pActivePlayer->gadgets->current == 1) {
        int standing = g_pActivePlayer->state == &g_pActivePlayer->stateBF8 ||
                       g_pActivePlayer->state == &g_pActivePlayer->stateB8C;
        int canUse = 0;

        if (!state->checkAlert || !Alert_IsPlayerEngaged__Fv()) {
            canUse = standing;
        }

        if (distSq <= 1.66667f * 1.66667f && facing > D_L01_003B0A88 && canUse) {
            char *text;
            int input;

            HUDHELP_showHelp__FPCciUibT3(D_L01_002A9008, -0xE0, 0xFFFFFFFF, 1, 0);
            RESET_PROMPT_ONCE();
            text = GetStr__Fi(0x703);
            HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
            input = HUD_PromptGetLastInput__FPCc(text);
            if (input == 1) {
                PLAYER *player;

                state->unk_4C = 0;
                player = g_pActivePlayer;
                if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
                    FIRSTPERSON_ExitState__FP6PLAYERb(player, 0);
                }
                self->mode = 1;
            }
        }
    } else {
        PhoneBooth_UpdateTransistions__FP4Moby(self);
        if ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x10) && GLOBAL_GetFlag__FUiUc(0xB7, 0xFF)) {
            state->unk_4C = 1;
        }
    }
}
