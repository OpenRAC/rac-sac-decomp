/* Begin__25Lvl07Camera_CapturedClank -- 88 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Fails the mission because the camera saw Clank; the message depends on whether
 * he had dropped his disguise.
 */

typedef struct CLANK CLANK;

typedef struct CameraParams {
    char pad_00[0x38];
    struct Moby *bottom;    /* 0x38 */
} CameraParams;

typedef struct Moby {
    char pad_00[0x54];
    CameraParams *params;   /* 0x54 */
} Moby;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

extern CLANK *g_pActivePlayer;
extern int Lvl07CameraBottom_DidBrakeDisguise__FP4Moby(Moby *moby);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(CLANK *clank, Moby *moby, int text);

void Begin__25Lvl07Camera_CapturedClank(State *self)
{
    CLANK *clank = g_pActivePlayer;
    Moby *moby = self->owner->moby;
    int text = Lvl07CameraBottom_DidBrakeDisguise__FP4Moby(moby->params->bottom) ? 0xA67 : 0xA66;

    CLANK_MissionFailed__FP5CLANKP4Mobyi(clank, moby, text);
}
