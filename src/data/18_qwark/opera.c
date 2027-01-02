/* Address of the object that runs the alien verse. */
MobyAddress opera_alien_verse_moby[1] = {0}; /* D_L18_002141D0 */

/* Butterflies killed in a row without landing. */
u32 opera_butterfly_combo_count[1] = {0}; /* D_L18_002141EC */

/* Address of the object that runs the butterfly verse. */
MobyAddress opera_butterfly_verse_moby[1] = {0}; /* D_L18_002141F0 */

/* Address of the dam Qwark. */
MobyAddress opera_dam_qwark_moby[2] = {0}; /* D_L18_00214210 */

SpotlightParams opera_dam_qwark_spotlight[1] = {
#include "data_inc/D_L18_00214218.inc"
};

/* Address of the object that repeats the help. */
u32 opera_help_moby[1] = {0}; /* D_L18_00214248 */

u8 opera_help_sea_god_kissed[1] = {0}; /* D_L18_0021424C */

u8 opera_help_sea_god_in_the_mood[3] = {0}; /* D_L18_0021424D */

/* Address of the laser Qwark. */
MobyAddress opera_laser_qwark_moby[2] = {0}; /* D_L18_00214250 */

/* Line systems of the beams of the laser eyes. */
s32 opera_laser_eye_systems[3] = {
#include "data_inc/D_L18_00214258.inc"
};

/* Address of the object that runs the leak verse. */
MobyAddress opera_leak_verse_moby[1] = {0}; /* D_L18_00214264 */

MobyTypeAddress opera_lemur_shot_moby_type[1] = {0}; /* D_L18_0021426C */

/* Address of the object that runs the lemur verse. */
MobyAddress opera_lemur_verse_moby[1] = {0}; /* D_L18_00214270 */

/* Sine of the angle by which the bobbing turns in a frame. */
f32 opera_powerup_bob_sine[1] = {0}; /* D_L18_0021445C */

/* Cosine of the angle by which the bobbing turns in a frame. */
f32 opera_powerup_bob_cosine[1] = {0}; /* D_L18_00214460 */

/* Sine of the angle by which the powerup turns in a frame. */
f32 opera_powerup_turn_sine[1] = {0}; /* D_L18_00214464 */

/* Cosine of the angle by which the powerup turns in a frame. */
f32 opera_powerup_turn_cosine[1] = {0}; /* D_L18_00214468 */

MobyTypeAddress opera_powerup_moby_type[1] = {0}; /* D_L18_0021446C */

SpotlightParams opera_sea_god_spotlight[1] = {
#include "data_inc/D_L18_002144D0.inc"
};

/* Address of the object that runs the verse of the sea god. */
MobyAddress opera_sea_god_verse_moby[1] = {0}; /* D_L18_002144F0 */

/* Set once the data shared by the opera enemies is ready. */
u8 opera_shared_ready[4] = {0}; /* D_L18_00214F98 */

char opera_alien_verse_class_name[16] = {
#include "data_inc/D_L18_0024A968.inc"
};

char opera_butterfly_verse_class_name[24] = {
#include "data_inc/D_L18_0024AA58.inc"
};

char opera_help_class_name[16] = {
#include "data_inc/D_L18_0024AD48.inc"
};

char opera_laser_qwark_class_name[16] = {
#include "data_inc/D_L18_0024ADC0.inc"
};

char opera_leak_verse_class_name[16] = {
#include "data_inc/D_L18_0024AE38.inc"
};

char opera_lemur_shot_class_name[16] = {
#include "data_inc/D_L18_0024AF28.inc"
};

char opera_lemur_verse_class_name[16] = {
#include "data_inc/D_L18_0024AFA0.inc"
};

char opera_sea_god_verse_class_name[24] = {
#include "data_inc/D_L18_0024B2F8.inc"
};

char opera_stage_first_side_name[24] = {
#include "data_inc/D_L18_0024BBD8.inc"
};

char opera_stage_second_side_name[24] = {
#include "data_inc/D_L18_0024BBF0.inc"
};

char opera_stage_third_side_name[24] = {
#include "data_inc/D_L18_0024BC08.inc"
};

char opera_stage_fourth_side_name[24] = {
#include "data_inc/D_L18_0024BC20.inc"
};

char opera_stage_fifth_side_name[24] = {
#include "data_inc/D_L18_0024BC38.inc"
};

char opera_stage_back_drops_name[24] = {
#include "data_inc/D_L18_0024BC50.inc"
};

char opera_stage_floor_name[24] = {
#include "data_inc/D_L18_0024BC68.inc"
};

char opera_dam_qwark_pvars_name[24] = {
#include "data_inc/D_L18_0024C5B0.inc"
};

char opera_alien_verse_pvars_name[24] = {
#include "data_inc/D_L18_0024C8B8.inc"
};

char opera_laser_qwark_pvars_name[24] = {
#include "data_inc/D_L18_0024C8D0.inc"
};

/* Least and greatest distance of the sparkles from the butterfly. */
f32 opera_butterfly_sparkle_radius[2] = {0}; /* D_L18_0024C900 */

NavigateParams opera_butterfly_wander_navigation[1] = {
#include "data_inc/D_L18_0024C940.inc"
};

FireSmokeConfig opera_butterfly_explosion_smoke[1] = {
#include "data_inc/D_L18_0024C970.inc"
};

FireSmokeMotionSlot opera_butterfly_explosion_smoke_motion[1] = {
#include "data_inc/D_L18_0024C9A8.inc"
};

SparkleConfig opera_butterfly_explosion_sparkles[1] = {
#include "data_inc/D_L18_0024C9C8.inc"
};

char opera_butterfly_verse_pvars_name[32] = {
#include "data_inc/D_L18_0024C9F8.inc"
};

char opera_leak_verse_pvars_name[24] = {
#include "data_inc/D_L18_0024CAD8.inc"
};

char opera_lemur_verse_pvars_name[24] = {
#include "data_inc/D_L18_0024CAF0.inc"
};

char opera_sea_god_verse_pvars_name[24] = {
#include "data_inc/D_L18_0024CB08.inc"
};

char opera_help_pvars_name[16] = {
#include "data_inc/D_L18_0024CC88.inc"
};

SecurityLaserEndBurstConfig opera_laser_qwark_burst[1] = {
#include "data_inc/D_L18_0024CCF0.inc"
};

/* Least and greatest distance of the points that draw the shot. */
f32 opera_lemur_shot_radius_range[2] = {
#include "data_inc/D_L18_0024CDD0.inc"
};

GooSplashConfig opera_lemur_shot_splash[1] = {
#include "data_inc/D_L18_0024CDD8.inc"
};

char opera_lever_pvars_name[16] = {
#include "data_inc/D_L18_0024CDF0.inc"
};

char opera_sea_god_pvars_name[24] = {
#include "data_inc/D_L18_0024D118.inc"
};

Vec3 opera_sea_god_eye_offsets[8] = {
#include "data_inc/D_L18_0024D130.inc"
};

/* Functions that the collision controller calls for the opera enemies. */
CollisionVTable opera_collision_handlers[1] = {
#include "data_inc/D_L18_0024D948.inc"
};

MobyTypeInfo OperaAlienVerse_typeInfo[1] = {
#include "data_inc/OperaAlienVerse_typeInfo.inc"
};

MobyTypeInfo OperaButterflyVerse_typeInfo[1] = {
#include "data_inc/OperaButterflyVerse_typeInfo.inc"
};

MobyTypeInfo OperaDamQwark_typeInfo[1] = {
#include "data_inc/OperaDamQwark_typeInfo.inc"
};

MobyTypeInfo OperaHelp_typeInfo[1] = {
#include "data_inc/OperaHelp_typeInfo.inc"
};

MobyTypeInfo OperaLaserQwark_typeInfo[1] = {
#include "data_inc/OperaLaserQwark_typeInfo.inc"
};

MobyTypeInfo OperaLeakVerse_typeInfo[1] = {
#include "data_inc/OperaLeakVerse_typeInfo.inc"
};

MobyTypeInfo OperaLemurShot_typeInfo[1] = {
#include "data_inc/OperaLemurShot_typeInfo.inc"
};

MobyTypeInfo OperaLemurVerse_typeInfo[1] = {
#include "data_inc/OperaLemurVerse_typeInfo.inc"
};

MobyTypeInfo OperaLever_typeInfo[1] = {
#include "data_inc/OperaLever_typeInfo.inc"
};

MobyTypeInfo OperaPowerup_typeInfo[1] = {
#include "data_inc/OperaPowerup_typeInfo.inc"
};

MobyTypeInfo OperaSeaGodVerse_typeInfo[1] = {
#include "data_inc/OperaSeaGodVerse_typeInfo.inc"
};

MobyTypeInfo OperaSeaGod_typeInfo[1] = {
#include "data_inc/OperaSeaGod_typeInfo.inc"
};

VirtualEntry _vt$10OperaChase[16] = {
#include "data_inc/_vt$10OperaChase.inc"
};

VirtualEntry _vt$10OperaDeath[16] = {
#include "data_inc/_vt$10OperaDeath.inc"
};

VirtualEntry _vt$10OperaEnter[16] = {
#include "data_inc/_vt$10OperaEnter.inc"
};

VirtualEntry _vt$15OperaAlienDeath[16] = {
#include "data_inc/_vt$15OperaAlienDeath.inc"
};

VirtualEntry _vt$15OperaReposition[16] = {
#include "data_inc/_vt$15OperaReposition.inc"
};

VirtualEntry _vt$18OperaAlienLargeBud[16] = {
#include "data_inc/_vt$18OperaAlienLargeBud.inc"
};

VirtualEntry _vt$19OperaButterflyEnter[16] = {
#include "data_inc/_vt$19OperaButterflyEnter.inc"
};

VirtualEntry _vt$20OperaButterflyWander[16] = {
#include "data_inc/_vt$20OperaButterflyWander.inc"
};

VirtualEntry _vt$21OperaAlienSmallLaunch[16] = {
#include "data_inc/_vt$21OperaAlienSmallLaunch.inc"
};

VirtualEntry _vt$21OperaButterflyExplode[16] = {
#include "data_inc/_vt$21OperaButterflyExplode.inc"
};

VirtualEntry _vt$9OperaSpew[17] = {
#include "data_inc/_vt$9OperaSpew.inc"
};
