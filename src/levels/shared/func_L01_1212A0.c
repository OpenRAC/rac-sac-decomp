/* func_L01_1212A0 -- 768 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows a help hint about sleeping: a fixed one for one object of level 4,
 * sometimes one of two on level 13, else sometimes a random one of the
 * general hints that were not shown yet.
 */

typedef struct {
    char pad_00[0x5C];
    int unk_5C;             /* 0x5C */
} HintObject;

typedef struct {
    int id;                 /* 0x00 */
    const char *text;       /* 0x04 */
} Hint;

extern int G_levelId;
extern const char D_L01_002AA2B8[]; /* "ht_sleep_job" */
extern const char D_L01_002AA2C8[]; /* "ht_cashout" */
extern const char D_L01_002AA2D8[]; /* "ht_roundhouse" */
extern const char D_L01_002AA2E8[]; /* "ht_bedtime" */
extern const char D_L01_002AA2F8[]; /* "ht_getting_started" */
extern const char D_L01_002AA310[]; /* "ht_goodnight" */
extern const char D_L01_002AA320[]; /* "ht_sleep_tight" */

extern int rand(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP(text, id)                                          \
    do {                                                             \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0);    \
    } while (0)

typedef struct { unsigned char value; } Bool;

static __inline__ Bool Chance(float probability)
{
    Bool result;

    result.value = rand() * (1.0f / 2147483648.0f) <= probability;
    return result;
}

void func_L01_1212A0(HintObject *self)
{
    if (G_levelId == 4 && self->unk_5C == 0x4A8953EE) {
        SHOW_HELP(D_L01_002AA2B8, -0x18A);
        return;
    }
    if (G_levelId == 13 && Chance(0.25f).value) {
        if (!HUDHELP_WasShown__Fi(-0x15E) && HUDHELP_WasShown__Fi(-0x161)) {
            SHOW_HELP(D_L01_002AA2C8, -0x15E);
            return;
        }
        if (!HUDHELP_WasShown__Fi(-0x161) && HUDHELP_WasShown__Fi(-0x15E)) {
            SHOW_HELP(D_L01_002AA2D8, -0x161);
            return;
        }
        if (HUDHELP_WasShown__Fi(-0x15E) && HUDHELP_WasShown__Fi(-0x161)) {
            if (rand() & 1) {
                SHOW_HELP(D_L01_002AA2D8, -0x161);
            } else {
                SHOW_HELP(D_L01_002AA2C8, -0x15E);
            }
            return;
        }
    }
    if (Chance(0.1f).value) {
        Hint hints[5];
        int count = 0;

        if (!HUDHELP_WasShown__Fi(-0x170)) {
            hints[count].id = -0x170;
            hints[count].text = D_L01_002AA2E8;
            count++;
        }
        if (!HUDHELP_WasShown__Fi(-0x173)) {
            hints[count].id = -0x173;
            hints[count].text = D_L01_002AA2F8;
            count++;
        }
        if (!HUDHELP_WasShown__Fi(-0x174)) {
            hints[count].id = -0x174;
            hints[count].text = D_L01_002AA310;
            count++;
        }
        if (!HUDHELP_WasShown__Fi(-0x18B)) {
            hints[count].id = -0x18B;
            hints[count].text = D_L01_002AA320;
            count++;
        }
        if (!HUDHELP_WasShown__Fi(-0x18A)) {
            hints[count].id = -0x18A;
            hints[count].text = D_L01_002AA2B8;
            count++;
        }
        if (count > 0) {
            Hint *hint = &hints[rand() % count];

            HUDHELP_showHelp__FPCciUibT3(hint->text, hint->id, 0xFFFFFFFF, 0, 0);
        }
    }
}
