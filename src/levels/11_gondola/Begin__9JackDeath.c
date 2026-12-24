/* Begin__9JackDeath -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts Jack's death: the usual death, with a flag of his content cleared and the help
 * line for the victory.
 */

typedef struct JackContent {
    char pad_00[0x30];
    unsigned char field_30;         /* 0x30 */
} JackContent;

typedef struct StateMachine {
    char pad_00[0xC];
    JackContent *content;           /* 0x0C */
} StateMachine;

typedef struct JackDeath {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} JackDeath;

extern void Begin__10BasicDeath(JackDeath *self);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

extern const char D_L11_002C1AF8[];    /* "qw_jack_win" */

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

void Begin__9JackDeath(JackDeath *self)
{
    Begin__10BasicDeath(self);
    self->machine->content->field_30 = 0;
    SHOW_HELP(D_L11_002C1AF8, -0x128);
}
