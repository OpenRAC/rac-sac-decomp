/* Begin__23BoltThief_CapturedClank -- 116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clears the turning values, starts one of two animations at random and fails
 * the mission.
 */

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct CapturedClankData {
    float turnSpeed;            /* 0x00 */
    float turnAngle;            /* 0x04 */
} CapturedClankData;

typedef struct StateMachine {
    char pad_00[0xC];
    CapturedClankData *data;       /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_CapturedClank {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_CapturedClank;

extern Player *g_pActivePlayer;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart,
                                               float start);
extern void CLANK_MissionFailed__FP5CLANKP4Mobyi(Player *clank, Moby *moby, int text);

void Begin__23BoltThief_CapturedClank(BoltThief_CapturedClank *self)
{
    CapturedClankData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, (rand() & 1) ? 2 : 9, 0.125f, 0, 1, 0.0f);
    CLANK_MissionFailed__FP5CLANKP4Mobyi(g_pActivePlayer, moby, 0xA66);
}
