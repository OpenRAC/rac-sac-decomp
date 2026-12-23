/* Die__20ArenaSpiderBot_Death -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the spider bot up, removes it and lets Ratchet comment on it when the
 * bot was of the big form.
 */

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id; /* 0x20 */
    char pad_24[0x10];
} MobyForm; /* 0x34 bytes */

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct ArenaSpiderBot_Death {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} ArenaSpiderBot_Death;

extern int rand(void);
extern void ArenaSpiderBot_BlowUp__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

void Die__20ArenaSpiderBot_Death(ArenaSpiderBot_Death *self)
{
    Moby *moby = self->machine->moby;

    ArenaSpiderBot_BlowUp__FP4Moby(moby);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    if (moby->type->forms[moby->form].id == 0x678A6238) {
        if (rand() & 1) {
            HUDHELP_showHelp__FPCciUibT3("ht_ratchet_yes", -0xF8, 0xF, 0, 0);
        } else {
            HUDHELP_showHelp__FPCciUibT3("ht_ratchet_yeah", -0xF9, 0xF, 0, 0);
        }
    }
}
