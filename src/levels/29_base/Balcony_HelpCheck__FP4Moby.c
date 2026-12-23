/* Balcony_HelpCheck__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the help on cutting the tethers once, when the player comes within 20 units of
 * the balcony.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct PlayerPtr {
    PLAYER *player;                 /* 0x00 */
} PlayerPtr;

extern PlayerPtr g_pActivePlayer;
extern const char D_L29_002BA948[];
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3,
                                         int a4);

/* Shows a help message with the default flags. */
#define SHOW_HELP(text, id)                                             \
    do {                                                                \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);       \
    } while (0)

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Balcony_HelpCheck__FP4Moby(Moby *self)
{
    if (!HUDHELP_WasShown__Fi(-0xB3)) {
        if (DistanceSquaredXZ(&self->pos, &g_pActivePlayer.player->moby->pos) < 400.0f)
            SHOW_HELP(D_L29_002BA948, -0xB3);
    }
}
