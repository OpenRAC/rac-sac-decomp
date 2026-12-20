/* GetAttkConfig__15JOAT_Reposition -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the attack configuration for the reposition's current state by
 * comparing its state pointer against the known state sub-blocks. Returns
 * the matching JackShared configuration, or 0 when none matches.
 */

struct JOAT_Reposition;

struct JOATData {
    char pad_00[0x58];
    char *state58;                              /* 0x58 */
};

struct JOATLink {
    char pad_00[0x10];
    struct JOATData *data10;                    /* 0x10 */
};

struct JOAT_Reposition {
    char pad_00[0x04];
    struct JOATLink *link4;                     /* 0x04 */
};

extern void *JackShared_GetBombAttackConfig__Fv(void);
extern void *JackShared_GetHatAttackConfig__Fv(void);
extern void *JackShared_GetCardAttackConfig__Fv(void);
extern void *JackShared_GetMissileLaunchConfig__Fv(void);
extern void *JackShared_GetHenchbotLaunchConfig__Fv(void);

void *GetAttkConfig__15JOAT_Reposition(struct JOAT_Reposition *self)
{
    char *state = self->link4->data10->state58;

    if (*(char **)(state + 0x20) == state + 0xB8) {
        return JackShared_GetBombAttackConfig__Fv();
    }
    if (*(char **)(state + 0x20) == state + 0x88) {
        return JackShared_GetHatAttackConfig__Fv();
    }
    if (*(char **)(state + 0x20) == state + 0x94) {
        return JackShared_GetCardAttackConfig__Fv();
    }
    if (*(char **)(state + 0x20) == state + 0xD0) {
        return JackShared_GetMissileLaunchConfig__Fv();
    }
    if (*(char **)(state + 0x20) == state + 0xC4) {
        return JackShared_GetHenchbotLaunchConfig__Fv();
    }
    return 0;
}
