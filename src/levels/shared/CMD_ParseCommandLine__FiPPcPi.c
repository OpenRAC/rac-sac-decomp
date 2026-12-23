/* CMD_ParseCommandLine__FiPPcPi -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the command line options: passes the network ids on, stores the level
 * number and returns the set of options found.
 */

/* Options, both as the option whose value comes next and as result flags. */
enum {
    CMD_NONE = 0,
    CMD_SKIP = 0x1,
    CMD_GAME_ID = 0x2,
    CMD_MCP_ID = 0x4,
    CMD_MCP_GLOBALS = 0x8,
    CMD_MY_MSG_BOX = 0x10,
    CMD_THEIR_MSG_BOX = 0x20,
    CMD_LEVEL = 0x40,
    CMD_NETWORK = 0x80,
    CMD_APCTL = 0x100,
    CMD_ADHOC = 0x200,
    CMD_S = 0x400,
    CMD_C = 0x800,
    CMD_GAME_TYPE = 0x1000,
    CMD_TYPE_1 = 0x2000,
    CMD_TYPE_2 = 0x4000,
    CMD_TYPE_CTF = 0x8000
};

extern const char D_FE_00114BF8[]; /* "apctl" */
extern const char D_FE_00114C00[]; /* "adhoc" */
extern const char D_FE_00114C08[];
extern const char D_FE_00114C10[];
extern const char D_FE_00114C18[]; /* "ctf" */
extern int atoi(const char *);
extern int strcmp(const char *, const char *);
extern void MCPI_SetGameId__Fi(int id);
extern void MCPI_SetMcpId__Fi(int id);
extern void MCPI_SetMcpGlobals__Fi(int globals);
extern void MCPI_SetMyMsgBoxId__Fi(int id);
extern void MCPI_SetTheirMsgBoxId__Fi(int id);

int CMD_ParseCommandLine__FiPPcPi(int argc, char **argv, int *level)
{
    int flags = 0;
    int option = CMD_NONE;
    int i;

    for (i = 0; i < argc; i++) {
        char *arg = argv[i];

        switch (option) {
        case CMD_NONE:
            if (arg[0] == '-') {
                switch (arg[1]) {
                case 'a':
                    break;
                case 'g':
                    option = CMD_MCP_GLOBALS;
                    break;
                case 'i':
                    if (arg[2] == 'm')
                        option = CMD_MCP_ID;
                    else if (arg[2] == 'g')
                        option = CMD_GAME_ID;
                    break;
                case 'l':
                    option = CMD_LEVEL;
                    break;
                case 'm':
                    if (arg[2] == 'm')
                        option = CMD_MY_MSG_BOX;
                    else if (arg[2] == 't')
                        option = CMD_THEIR_MSG_BOX;
                    break;
                case 'w':
                    option = CMD_SKIP;
                    break;
                case 'n':
                    option = CMD_NETWORK;
                    break;
                case 'c':
                    flags |= CMD_C;
                    break;
                case 's':
                    flags |= CMD_S;
                    break;
                case 't':
                    option = CMD_GAME_TYPE;
                    break;
                }
            }
            break;
        case CMD_GAME_ID:
            flags |= CMD_GAME_ID;
            MCPI_SetGameId__Fi(atoi(arg));
            option = CMD_NONE;
            break;
        case CMD_MCP_ID:
            flags |= CMD_MCP_ID;
            MCPI_SetMcpId__Fi(atoi(arg));
            option = CMD_NONE;
            break;
        case CMD_MCP_GLOBALS:
            flags |= CMD_MCP_GLOBALS;
            MCPI_SetMcpGlobals__Fi(atoi(arg));
            option = CMD_NONE;
            break;
        case CMD_MY_MSG_BOX:
            flags |= CMD_MY_MSG_BOX;
            MCPI_SetMyMsgBoxId__Fi(atoi(arg));
            option = CMD_NONE;
            break;
        case CMD_THEIR_MSG_BOX:
            flags |= CMD_THEIR_MSG_BOX;
            MCPI_SetTheirMsgBoxId__Fi(atoi(arg));
            option = CMD_NONE;
            break;
        case CMD_NETWORK:
            if (strcmp(arg, D_FE_00114BF8) == 0)
                flags |= CMD_APCTL;
            else if (strcmp(arg, D_FE_00114C00) == 0)
                flags |= CMD_ADHOC;
            option = CMD_NONE;
            break;
        case CMD_LEVEL:
            if (level != 0) {
                flags |= CMD_LEVEL;
                *level = atoi(arg);
            }
            option = CMD_NONE;
            break;
        case CMD_GAME_TYPE:
            if (strcmp(arg, D_FE_00114C08) == 0)
                flags |= CMD_TYPE_1;
            else if (strcmp(arg, D_FE_00114C10) == 0)
                flags |= CMD_TYPE_2;
            else if (strcmp(arg, D_FE_00114C18) == 0)
                flags |= CMD_TYPE_CTF;
            option = CMD_NONE;
            break;
        case CMD_SKIP:
            option = CMD_NONE;
            break;
        }
    }
    return flags;
}
