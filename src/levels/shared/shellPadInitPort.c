/* shellPadInitPort -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the state of one controller, starts the pad library the first time
 * and opens the port with the transfer buffer at the start of that state.
 */

typedef struct ShellPad {
    unsigned char dma[0x100];       /* 0x000 */
    int unk_100;                    /* 0x100 */
    int unk_104;                    /* 0x104 */
    int unk_108;                    /* 0x108 */
    int unk_10C;                    /* 0x10C */
    int unk_110;                    /* 0x110 */
    int unk_114;                    /* 0x114 */
    int port;                       /* 0x118 */
    int slot;                       /* 0x11C */
    short unk_120;                  /* 0x120 */
    char pad_122[2];
    int unk_124;                    /* 0x124 */
    int unk_128;                    /* 0x128 */
    int unk_12C;                    /* 0x12C */
    int unk_130;                    /* 0x130 */
    int unk_134;                    /* 0x134 */
    char pad_138[4];
    unsigned char unk_13C[4];       /* 0x13C */
    short unk_140[4];               /* 0x140 */
    char pad_148[0x16C - 0x148];
    unsigned char unk_16C[12];      /* 0x16C */
    unsigned char motors[6];        /* 0x178 */
    unsigned char motorAlign[6];    /* 0x17E */
} ShellPad;

typedef struct PadLibrary {
    int started;
} PadLibrary;

extern PadLibrary D_FE_0010A528;
extern int scePadInit(int mode);
extern int scePadPortOpen(int port, int slot, void *addr);

void shellPadInitPort(ShellPad *self, int port, int slot, int arg3)
{
    int i;

    for (i = 0; i < 6; i++) {
        self->motors[i] = 0;
        self->motorAlign[i] = 0xFF;
    }
    for (i = 0; i < 12; i++) {
        self->unk_16C[i] = 0;
    }
    self->motorAlign[0] = 0;
    self->motorAlign[1] = 1;
    self->port = port;
    self->slot = slot;
    self->unk_124 = 0;
    self->unk_120 = 0;
    self->unk_134 = 0;
    self->unk_128 = 0;
    if (D_FE_0010A528.started == 0) {
        scePadInit(0);
        D_FE_0010A528.started = 1;
    }
    self->unk_13C[0] = 0;
    self->unk_13C[1] = 0;
    self->unk_13C[2] = 0;
    self->unk_13C[3] = 0;
    self->unk_140[0] = 0;
    self->unk_140[1] = 0;
    self->unk_140[2] = 0;
    self->unk_140[3] = 0;
    scePadPortOpen(port, slot, self);
    self->unk_100 = 0;
    self->unk_104 = 0;
    self->unk_108 = 0;
    self->unk_10C = 0;
    self->unk_110 = 0;
    self->unk_114 = 0;
    self->unk_130 = arg3;
}
