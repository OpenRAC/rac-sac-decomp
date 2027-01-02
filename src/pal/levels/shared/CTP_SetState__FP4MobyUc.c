/* CTP_SetState__FP4MobyUc -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Changes the state of a card table prop. Entering the creation state makes its moby and
 * reports it to the owner.
 */

typedef struct Moby Moby;
typedef void (*CreatedCallback)(void *context, Moby *created);

typedef struct CtpVars {
    Moby *created;
    unsigned int kind;
    CreatedCallback callback;
    void *context;
} CtpVars;

typedef struct CtpParams {
    char pad0[0x10];
    unsigned char id;
    char pad11;
    unsigned char owner;
} CtpParams;

struct Moby {
    char pad0[0x45];
    unsigned char state;
    char pad46[0xE];
    CtpParams *params;
    CtpVars *vars;
    char pad5C[0x14];
    float drawDistance;
};

extern unsigned int D_L01_002AEC88[];
extern unsigned int D_L01_002AEC98[];
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int form, unsigned int size, const void *matrix, unsigned char group);

void CTP_SetState__FP4MobyUc(Moby *moby, unsigned char state)
{
    CtpVars *vars = moby->vars;
    CtpParams *params = moby->params;

    switch (state) {
    case 0:
        vars->created = 0;
        break;
    case 1:
    case 2:
        moby->drawDistance = 25.0f;
        break;
    case 3:
        if (vars->kind != 0) {
            vars->created = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(D_L01_002AEC88[vars->kind], D_L01_002AEC98[vars->kind], moby, 0);
            if (vars->created != 0 && vars->kind == 1)
                vars->created->params->owner = params->id;
        }
        if (vars->callback != 0)
            vars->callback(vars->context, vars->created);
        vars->callback = 0;
        vars->context = 0;
        break;
    case 4:
        moby->drawDistance = 0.0f;
        break;
    }
    moby->state = state;
}
