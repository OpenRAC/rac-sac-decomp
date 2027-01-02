/* Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 960 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages Klunk when the hit comes from the fight controller. Without health left it empties the
 * boss bar, marks him as defeated and says his last line. At half the health it starts the movie
 * of the middle of the fight; otherwise it says the lines that go with the health left, each one
 * once.
 * When the damage is more than the health, it is cut to the health there was, as in the damage
 * function of the leak in the dam; nothing reads it after that. The compiler removed this step. In
 * the retail code it only shows in the order of two instructions: the new health is stored in
 * front of its comparison with zero, and not behind it.
 */

typedef struct VEC4 VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct KlunkParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} KlunkParams;

typedef struct KlunkContent {
    float health;                   /* 0x00 */
    char pad_04[0xA0];
    unsigned char midMoviePlayed;   /* 0xA4 */
} KlunkContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    KlunkParams *params;            /* 0x54 */
    KlunkContent *content;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

/* "kl_final_taunt1" */
extern const char D_L30_002951F8[];
/* "kl_death" */
extern const char D_L30_00295B18[];
/* "kl_damage_minor" */
extern const char D_L30_00295B28[];
/* "kl_final_taunt3" */
extern const char D_L30_00295B38[];
/* "kl_damage_more" */
extern const char D_L30_00295B48[];
/* "kl_final_taunt4" */
extern const char D_L30_00295B58[];
/* "kl_near_death" */
extern const char D_L30_00295B68[];
extern int G_levelId;

extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_Enable__Fb(unsigned char enable);
extern int VID_IsMoviePlaying__Fv(void);
extern struct AglMovie *VID_MovieRequest__FUibPFPv_vPviT1(unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);
extern void Klunk_MidMovieFinishedCB__FPv(void *arg);
extern float Klunk_GetCurrentHPPercent__FP4Moby(Moby *self);
extern int FinalBossFightController_HasSuitBeenActivated__FP4Moby9KlunkSuit(Moby *self, int suit);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

/* Takes the damage off the health; tells whether nothing is left. The damage is cut to the health there was. */
static __inline__ int LoseHealth(float *health, float *damage)
{
    *health -= *damage;
    if (*health < 0.0f)
        *damage += *health;
    return *health <= 0.0f;
}

int Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    KlunkParams *params = self->params;

    if (source != 0 && source->type->id == 0x3784772E) {
        KlunkContent *content = self->content;
        unsigned char defeated;
        float percent;

        defeated = LoseHealth(&content->health, &damage);
        if (defeated) {
            content->health = 0.0f;
            HUDBOSSBAR_Refresh__FUiffUc(0x1774,
                ENEMYSTATS_GetHealth__FUiUib(0xDD406F08, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                content->health, 75);
            self->flags |= 8;
            SHOW_HELP(D_L30_00295B18, -466);
            return 3;
        }
        percent = Klunk_GetCurrentHPPercent__FP4Moby(self);
        if (percent <= 0.5f && !content->midMoviePlayed) {
            if (!HUDHELP_IsHelpShowing__Fv()) {
                if (!VID_IsMoviePlaying__Fv())
                    VID_MovieRequest__FUibPFPv_vPviT1(2, 1, Klunk_MidMovieFinishedCB__FPv, self, 0, 1);
                HUDHELP_Enable__Fb(0);
            }
            return 2;
        }
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-451) && percent <= 0.9f)
            SHOW_HELP(D_L30_002951F8, -451);
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-458) && percent <= 0.75f)
            SHOW_HELP(D_L30_00295B28, -458);
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-453) && percent <= 0.6f)
            SHOW_HELP(D_L30_00295B38, -453);
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-459) && percent <= 0.5f)
            SHOW_HELP(D_L30_00295B48, -459);
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-454)
            && (percent <= 0.4f
                || FinalBossFightController_HasSuitBeenActivated__FP4Moby9KlunkSuit(params->controller, 2)))
            SHOW_HELP(D_L30_00295B58, -454);
        if (!HUDHELP_IsHelpShowing__Fv() && !HUDHELP_WasShown__Fi(-460) && percent <= 0.25f)
            SHOW_HELP(D_L30_00295B68, -460);
        return 2;
    }
    return 0;
}
