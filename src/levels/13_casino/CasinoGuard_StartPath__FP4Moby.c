/* CasinoGuard_StartPath__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the guard's alert flag and, when the path record is active,
 * switches the moby's threat level to 2 around the zero vector.
 */

struct CasinoGuardAlert {
    unsigned char pad00[0x24];
    unsigned char alertData[0x70];  /* 0x24 */
    unsigned char flag94;           /* 0x94 */
};

struct CasinoGuardPath {
    unsigned char pad00[0x34];
    void *moby;                     /* 0x34 */
    unsigned char pad38[0x1A];
    unsigned char active;           /* 0x52 */
};

struct CasinoGuardMoby {
    unsigned char pad00[0x54];
    struct CasinoGuardPath *path;   /* 0x54 */
    struct CasinoGuardAlert *alert; /* 0x58 */
};

extern char G_ZeroVector[];
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(void *a, void *b, void *c, int level, void *zero);

void CasinoGuard_StartPath__FP4Moby(struct CasinoGuardMoby *self)
{
    struct CasinoGuardAlert *alert = self->alert;
    struct CasinoGuardPath *path = self->path;

    alert->flag94 = 0;
    if (path->active != 0)
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(path->moby, self, alert->alertData, 2, G_ZeroVector);
}
