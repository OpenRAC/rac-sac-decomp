/* Update__19WeaponPullOutSyncedf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the base update, then matches the arm animation time to the player's
 * own unless this update is the first of the state.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;          /* 0x260 */
    char pad_264[0x188];
    float weaponAnimTime; /* 0x3EC */
} PLAYER;

typedef struct SyncData {
    unsigned char first;   /* 0x00 */
} SyncData;

typedef struct WeaponStateMachine {
    char pad_00[0x0C];
    SyncData *data;      /* 0x0C */
    PLAYER *player;      /* 0x10 */
} WeaponStateMachine;

typedef struct WeaponPullOutSynced {
    int unk_00;
    WeaponStateMachine *machine; /* 0x04 */
} WeaponPullOutSynced;

extern void Update__13WeaponPullOutf(WeaponPullOutSynced *self, float dt);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

void Update__19WeaponPullOutSyncedf(WeaponPullOutSynced *self, float dt)
{
    SyncData *data;
    PLAYER *player;

    Update__13WeaponPullOutf(self, dt);
    player = self->machine->player;
    data = self->machine->data;
    if (!data->first) {
        player->weaponAnimTime = MOBY_GetMobyAnimTime__FPC4Moby(player->moby);
    }
    data->first = 0;
}
