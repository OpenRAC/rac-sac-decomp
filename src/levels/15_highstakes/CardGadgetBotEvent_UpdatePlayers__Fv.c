/* CardGadgetBotEvent_UpdatePlayers__Fv -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives each idle card player a random new animation mode. The second block
 * tests the Russian but changes the Arab, as the retail code does.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;        /* 0x45 */
    unsigned char phase;       /* 0x46 */
} Moby;

extern Moby *SexyBot_GetInstance__Fv(void);
extern Moby *ArabRussian_ArabGetInstance__Fv(void);
extern Moby *ArabRussian_RussianGetInstance__Fv(void);
extern int rand(void);

static __inline__ int RandomIndex(int count)
{
    return rand() % count;
}

void CardGadgetBotEvent_UpdatePlayers__Fv(void)
{
    if (SexyBot_GetInstance__Fv()->mode == 0) {
        int choice = RandomIndex(3);

        if (choice == 0) {
            SexyBot_GetInstance__Fv()->mode = 3;
            SexyBot_GetInstance__Fv()->phase = 0;
        } else if (choice == 1) {
            SexyBot_GetInstance__Fv()->mode = 2;
            SexyBot_GetInstance__Fv()->phase = 0;
        } else if (choice == 2) {
            SexyBot_GetInstance__Fv()->mode = 6;
            SexyBot_GetInstance__Fv()->phase = 0;
        }
    }
    if (ArabRussian_RussianGetInstance__Fv()->mode == 0) {
        int choice = RandomIndex(6);

        if (choice == 0) {
            ArabRussian_ArabGetInstance__Fv()->mode = 2;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        } else if (choice == 1) {
            ArabRussian_ArabGetInstance__Fv()->mode = 1;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        } else if (choice == 2) {
            ArabRussian_ArabGetInstance__Fv()->mode = 9;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        } else if (choice == 3) {
            ArabRussian_ArabGetInstance__Fv()->mode = 7;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        } else if (choice == 4) {
            ArabRussian_ArabGetInstance__Fv()->mode = 10;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        } else if (choice == 5) {
            ArabRussian_ArabGetInstance__Fv()->mode = 8;
            ArabRussian_ArabGetInstance__Fv()->phase = 0;
        }
    }
    if (ArabRussian_RussianGetInstance__Fv()->mode == 0) {
        int choice = RandomIndex(6);

        if (choice == 0) {
            ArabRussian_RussianGetInstance__Fv()->mode = 2;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        } else if (choice == 1) {
            ArabRussian_RussianGetInstance__Fv()->mode = 1;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        } else if (choice == 2) {
            ArabRussian_RussianGetInstance__Fv()->mode = 9;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        } else if (choice == 3) {
            ArabRussian_RussianGetInstance__Fv()->mode = 7;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        } else if (choice == 4) {
            ArabRussian_RussianGetInstance__Fv()->mode = 10;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        } else if (choice == 5) {
            ArabRussian_RussianGetInstance__Fv()->mode = 8;
            ArabRussian_RussianGetInstance__Fv()->phase = 0;
        }
    }
}
