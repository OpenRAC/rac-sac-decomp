/* func_L01_05DBC8 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears an actor's state bytes and flags, resets the attached mixer
 * record when there is one, and snaps the moby animation to its start.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_080CD8.c.
 */

struct Ent {
    int pad0;
    int link;                   /* 0x04 */
    char pad8[0x2C];           /* total size 0x34 */
};

struct Tbl {
    int pad0;
    struct Ent *ent;            /* 0x04 */
};

struct Sub {
    char pad0[0xA8];
    int dA8;                    /* 0xA8 */
    int dAC;                    /* 0xAC */
    int dB0;                    /* 0xB0 */
    int dB4;                    /* 0xB4 */
    int dB8;                    /* 0xB8 */
};

struct Actor {
    char pad0[0x40];
    struct Tbl *table;          /* 0x40 */
    unsigned char idx;          /* 0x44 */
    char pad45;
    unsigned char b46;          /* 0x46 */
    unsigned char b47;          /* 0x47 */
    struct Sub *sub;            /* 0x48 */
    char pad4C[0x64 - 0x4C];
    unsigned int flags;         /* 0x64 */
    char pad68[0x70 - 0x68];
    int w70;                    /* 0x70 */
    unsigned short h74;         /* 0x74 */
    unsigned char b76;          /* 0x76 */
    unsigned char b77;          /* 0x77 */
    unsigned char b78;          /* 0x78 */
    unsigned char b79;          /* 0x79 */
};

extern void ANIM_InitMixer__FP10ANIM_Mixer(struct Sub *s);
extern void MOBY_SnapMobyAnim__FP4MobyUif(void *moby, unsigned int u, float f);

void func_L01_05DBC8(struct Actor *a)
{
    struct Sub *s;
    struct Tbl *t;

    a->w70 = 0;
    t = a->table;
    a->b46 = 0;
    a->b78 = 0;
    a->b79 = 0;
    a->b47 = 0;
    a->h74 = 0;
    a->b77 = 0;
    a->b76 = 0;
    if (!t || !t->ent || !t->ent[a->idx].link)
        a->flags = (a->flags | 0x20) & ~0x40000;
    s = a->sub;
    if (s) {
        s->dB0 = 0;
        s->dB4 = 0;
        s->dA8 = 0;
        s->dAC = 0;
        s->dB8 = 0;
        ANIM_InitMixer__FP10ANIM_Mixer(s);
        MOBY_SnapMobyAnim__FP4MobyUif(a, 0, 0.0f);
    }
}
