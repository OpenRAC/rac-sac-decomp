/* HitEnd__18CasinoGuard_Patrol -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the controller's state is not flagged, marks the patrol data, copies
 * the controller matrix into it and re-validates the controller position
 * against the navigation data.
 *
 * Adapted from rac-sac-decomp src/levels/30_boss/PostAnimCallback__7MountedP4Moby.c.
 */

struct Navigate;

struct CasinoGuardPatrol {
    char pad_00[4];
    struct CasinoMoby *moby_04;     /* 0x04 */
};

struct CasinoMoby {
    char pad_00[0x10];
    struct CasinoControl *ctl_10;   /* 0x10 */
};

struct CasinoState {
    char pad_00[0x44];
    unsigned char flag_44;          /* 0x44 */
};

struct CasinoControl {
    float v_00[16];                 /* 0x00 .. 0x3C */
    char pad_40[0x14];
    struct CasinoState *state_54;   /* 0x54 */
    struct CasinoData *data_58;     /* 0x58 */
};

struct CasinoData {
    char pad_00[0x94];
    unsigned char flag_94;          /* 0x94 */
    char pad_95[3];
    float dst_98[16];               /* 0x98 .. 0xD7 */
};

extern void Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const struct Navigate *nav, float *pos, unsigned char *flag, unsigned int mode);

void HitEnd__18CasinoGuard_Patrol(struct CasinoGuardPatrol *self)
{
    struct CasinoControl *ctl;
    struct CasinoState *state;
    struct CasinoData *data;
    float *dst;
    float *src;

    ctl = self->moby_04->ctl_10;
    state = ctl->state_54;
    data = ctl->data_58;
    if (state->flag_44 == 0) {
        data->flag_94 = 1;
        dst = data->dst_98;
        src = ctl->v_00;
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[12] = src[12];
        dst[13] = src[13];
        dst[14] = src[14];
        dst[15] = src[15];
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(state, &src[12], 0, 4);
    }
}
