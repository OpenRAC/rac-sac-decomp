/* Lvl05CardGameController_Update__FP4Mobyf -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the camera of the card game: it looks at the seat that plays, or circles the
 * table between the games.
 */

typedef struct Moby Moby;

typedef struct CardGameParams {
    Moby *opponent;
} CardGameParams;

typedef struct CardGameVars {
    int pad0;
    unsigned int seat;
    char pad8[0x172];
    unsigned char hideHud;
} CardGameVars;

struct Moby {
    char pad0[0x54];
    CardGameParams *params;
    CardGameVars *vars;
    char pad5C[8];
    unsigned int flags;
};

extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int frames);
extern void HUDHELP_RefreshYOffset__FiUi(int offset, unsigned int frames);
extern void Lvl05CardGameController_TableCamRotateTo__Ff(float angle);
extern void Lvl05CardGameController_WideCamCircle__Fv(void);

void Lvl05CardGameController_Update__FP4Mobyf(Moby *moby, float dt)
{
    CardGameParams *params = moby->params;
    CardGameVars *vars = moby->vars;

    if (vars->hideHud) {
        SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        HUDHELP_RefreshYOffset__FiUi(-95, 2);
    }
    if (params->opponent != 0 && !(params->opponent->flags & 1))
        params->opponent = 0;
    switch (vars->seat) {
    case 0:
        Lvl05CardGameController_TableCamRotateTo__Ff(0.4712385f);
        break;
    case 1:
        Lvl05CardGameController_TableCamRotateTo__Ff(0.314159f);
        break;
    case 2:
        Lvl05CardGameController_TableCamRotateTo__Ff(0.0f);
        break;
    case 3:
        Lvl05CardGameController_TableCamRotateTo__Ff(-0.314159f);
        break;
    case 4:
        Lvl05CardGameController_TableCamRotateTo__Ff(-0.4712385f);
        break;
    case 5:
        Lvl05CardGameController_WideCamCircle__Fv();
        break;
    }
}
