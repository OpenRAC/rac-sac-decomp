s32 gcsletter_start_states[2] = {0}; /* D_L24_0025B808 */

ColliderCallbacks gcsletter_callbacks[1] = {
#include "data_inc/D_L24_0025B810.inc"
};

ACTOR_Type gcsletter_actor_type[1] = {
#include "data_inc/D_L24_0025B838.inc"
};

ACTOR_Type gcsfrag_actor_type[1] = {
#include "data_inc/D_L24_0025C700.inc"
};

/* Second point of the curve, in the space of the camera. */
VectorSlot gcspickupmodel_curve_offset[1] = {
#include "data_inc/D_L24_0025C7A8.inc"
};

VectorSlot gcspickupmodel_view_middle[1] = {
#include "data_inc/D_L24_0025C7B8.inc"
};

ACTOR_Type gcspickupmodel_actor_type[1] = {
#include "data_inc/D_L24_0025C7C8.inc"
};

/* Appear, flee, idle. */
ThreeActorStates gcsletter_states[1] = {
#include "data_inc/D_L24_0025D1B0.inc"
};

/* Numbers before the grid of the language screen. No code reads them. */
s32 language_screen_numbers[12] = {
#include "data_inc/D_PAL_L01_0025F218.inc"
};

/* Language at each place of the language screen, row by row. */
s32 language_screen_grid[12] = {
#include "data_inc/D_PAL_L01_0025F248.inc"
};

/* Color cycle of the selected flag on the language screen. */
tHUDCYCLEFX language_screen_color_cycle[1] = {
#include "data_inc/D_PAL_L01_0025F278.inc"
};

/* Selected column of the language screen. */
s32 language_screen_column[1] = {0}; /* D_PAL_L01_0025F2A0 */

/* Selected row of the language screen. */
s32 language_screen_row[1] = {0}; /* D_PAL_L01_0025F2A4 */

/* How far up the window with the name of a gadget moves. */
s32 quick_select_name_raise[1] = {
#include "data_inc/D_PAL_L01_00264118.inc"
};

/* How much taller the window with the name of a gadget is. */
s32 quick_select_name_extra_height[1] = {
#include "data_inc/D_PAL_L01_0026411C.inc"
};

/* How far to the left the window with the name of a gadget moves. */
s32 quick_select_name_shift_left[1] = {
#include "data_inc/D_PAL_L01_00264120.inc"
};

/* How much wider the window with the name of a gadget is. */
s32 quick_select_name_extra_width[1] = {0}; /* D_PAL_L01_00264124 */

/* Text scale of the name of a gadget in the one language that gets a smaller text. */
f32 quick_select_name_small_scale[1] = {
#include "data_inc/D_PAL_L01_00264128.inc"
};

/* Width and drop of each character of the second page. */
McpFontGlyph FontTableJapanNormal[256] = {
#include "data_inc/FontTableJapanNormal.inc"
};

/* Width and drop of each character. */
McpFontGlyph FontTableNormal[256] = {
#include "data_inc/FontTableNormal.inc"
};

Vec4 G_AtVector[1] = {
#include "data_inc/G_AtVector.inc"
};

Vec4 G_BackVector[1] = {
#include "data_inc/G_BackVector.inc"
};

Vec4 G_DownVector[1] = {
#include "data_inc/G_DownVector.inc"
};

/* Damage of each hazard in each level. */
HazardDamage G_HazardDamageLookup[31] = {
#include "data_inc/G_HazardDamageLookup.inc"
};

u8 G_InQuickSelectUnpause[1] = {0}; /* G_InQuickSelectUnpause */

u32 G_LWInstances[1] = {0}; /* G_LWInstances */

/* Count of the languages. */
u32 G_LangMax[2] = {
#include "data_inc/G_LangMax.inc"
};

/* Numbers of the texts that name the languages. */
s32 G_Languages[12] = {
#include "data_inc/G_Languages.inc"
};

Vec4 G_LeftVector[1] = {
#include "data_inc/G_LeftVector.inc"
};

/* Holds back the messages of the memory card. */
u8 G_NetworkSupressingMemcard[1] = {0}; /* G_NetworkSupressingMemcard */

Vec4 G_OneVector[1] = {
#include "data_inc/G_OneVector.inc"
};

u8 G_QuickselectAllowed[3] = {0}; /* G_QuickselectAllowed */

Vec4 G_RightVector[1] = {
#include "data_inc/G_RightVector.inc"
};

/* Lists the movies that are still locked too. */
u8 G_SCRNCINEMATICS_ShowAllMovies[3] = {0}; /* G_SCRNCINEMATICS_ShowAllMovies */

DataAddress G_UberBOG[1] = {0}; /* G_UberBOG */

Vec4 G_UpVector[1] = {
#include "data_inc/G_UpVector.inc"
};

Vec4 G_ZeroVector[1] = {0}; /* G_ZeroVector */

/* Shows the save message although the memory card is busy. */
u8 G_autosaveForce[1] = {0}; /* G_autosaveForce */

/* Asks for a picture of the screen. */
u8 G_bSaveScreenShot[SIZE_G_bSaveScreenShot] = {0}; /* G_bSaveScreenShot */

DataAddress G_bogDataTop[1] = {0}; /* G_bogDataTop */

u32 G_collisionMeshDrawFlags[1] = {0}; /* G_collisionMeshDrawFlags */

DataAddress G_collisionSurfaceTypeDefs[1] = {0}; /* G_collisionSurfaceTypeDefs */

/* Scale of the hovering vehicle of the player. */
f32 G_cvhScale[1] = {
#include "data_inc/G_cvhScale.inc"
};

AudioEventParams G_defaultEnemyCryForHelp[1] = {
#include "data_inc/G_defaultEnemyCryForHelp.inc"
};

f32 G_dropshipHenchbotFallTime[2] = {
#include "data_inc/G_dropshipHenchbotFallTime.inc"
};

s32 G_dsDefaultFadeDecement[2] = {
#include "data_inc/G_dsDefaultFadeDecement.inc"
};

s32 G_dsDefaultFadeTime[1] = {
#include "data_inc/G_dsDefaultFadeTime.inc"
};

DeathSparklesGhostParams G_dsDefaultGhostParams[1] = {
#include "data_inc/G_dsDefaultGhostParams.inc"
};

DeathSparklesParams G_dsDefaultParams[1] = {
#include "data_inc/G_dsDefaultParams.inc"
};

ExplosionColorConfig G_explosionColorConfigDefault[1] = {
#include "data_inc/G_explosionColorConfigDefault.inc"
};

ExplosionConfig G_explosionConfigDefault[1] = {
#include "data_inc/G_explosionConfigDefault.inc"
};

/* Asks the gadget setup to begin the hardcore mode. */
u8 G_initHardcoreMode[3] = {0}; /* G_initHardcoreMode */

/* Value of a handle that plays nothing. */
u32 G_invalidSoundHandle[1] = {0}; /* G_invalidSoundHandle */

/* No animations for a launch. */
LaunchAnims G_kb_null_anims[1] = {0}; /* G_kb_null_anims */

u8 G_listSaveFromGame[1] = {0}; /* G_listSaveFromGame */

u8 G_listSaveFromHardcorePrompt[1] = {0}; /* G_listSaveFromHardcorePrompt */

LWSHRAPNEL_VTable G_lwshrapnel_defaultVTable[1] = {0}; /* G_lwshrapnel_defaultVTable */

MoverMobyConfig G_moverMoby_defaultStaticMoverConfig[1] = {
#include "data_inc/G_moverMoby_defaultStaticMoverConfig.inc"
};

s32 G_nActiveMobys[1] = {0}; /* G_nActiveMobys */

s32 G_nCollisionSurfaceTypes[1] = {0}; /* G_nCollisionSurfaceTypes */

u32 G_nLWInstancesCurr[1] = {0}; /* G_nLWInstancesCurr */

u32 G_nLWInstancesMax[1] = {0}; /* G_nLWInstancesMax */

NavigateFunctions G_navigateVTable[1] = {
#include "data_inc/G_navigateVTable.inc"
};

NavigateFunctions G_navmeshVTable[1] = {
#include "data_inc/G_navmeshVTable.inc"
};

SpotlightParams G_nightWatchmanSharedDefaultSpotlightParams[1] = {
#include "data_inc/G_nightWatchmanSharedDefaultSpotlightParams.inc"
};

DataAddress G_pPrimaryCollisionMesh[1] = {0}; /* G_pPrimaryCollisionMesh */

CallbackAddress G_pProcessErrmsgFunc[1] = {0}; /* G_pProcessErrmsgFunc */

DataAddress G_slidePSandSound[1] = {0}; /* G_slidePSandSound */

s32 G_slideSandDustSystem[1] = {
#include "data_inc/G_slideSandDustSystem.inc"
};

u16 G_updating[3] = {
#include "data_inc/G_updating.inc"
};

f32 G_yClampDist[1] = {
#include "data_inc/G_yClampDist.inc"
};

tMISSION L10_ClankFinalBoss_Missions[1] = {
#include "data_inc/L10_ClankFinalBoss_Missions.inc"
};

tMISSION L10_ClankStealth_Missions[1] = {
#include "data_inc/L10_ClankStealth_Missions.inc"
};

tMISSION L10_Gadgetbot_Missions[3] = {
#include "data_inc/L10_Gadgetbot_Missions.inc"
};

tMISSION L1_Museum_Missions[3] = {
#include "data_inc/L1_Museum_Missions.inc"
};

tMISSION L1_Museum_Timing[1] = {
#include "data_inc/L1_Museum_Timing.inc"
};

tMISSION L1_RatchetArena_Missions[2] = {
#include "data_inc/L1_RatchetArena_Missions.inc"
};

tMISSION L2_ClankStealth_Missions[4] = {
#include "data_inc/L2_ClankStealth_Missions.inc"
};

tMISSION L2_GiantQwark_Missions[1] = {
#include "data_inc/L2_GiantQwark_Missions.inc"
};

tMISSION L3_Countess_Missions[1] = {
#include "data_inc/L3_Countess_Missions.inc"
};

tMISSION L3_Ratchetarena_Missions[2] = {
#include "data_inc/L3_Ratchetarena_Missions.inc"
};

tMISSION L3_Snowboarding_Missions[2] = {
#include "data_inc/L3_Snowboarding_Missions.inc"
};

tMISSION L4_FollowKingpin_Missions[2] = {
#include "data_inc/L4_FollowKingpin_Missions.inc"
};

tMISSION L4_Gondolas_Missions[2] = {
#include "data_inc/L4_Gondolas_Missions.inc"
};

tMISSION L5_ClankStealth_Missions[2] = {
#include "data_inc/L5_ClankStealth_Missions.inc"
};

tMISSION L5_HighStakes_Missions[1] = {
#include "data_inc/L5_HighStakes_Missions.inc"
};

tMISSION L5_RatchetArena_Missions[2] = {
#include "data_inc/L5_RatchetArena_Missions.inc"
};

tMISSION L6_OperaAndLabMissions[2] = {
#include "data_inc/L6_OperaAndLabMissions.inc"
};

tMISSION L6_QwarkOpera_Missions[1] = {
#include "data_inc/L6_QwarkOpera_Missions.inc"
};

tMISSION L6_SpeedboatingMissions[2] = {
#include "data_inc/L6_SpeedboatingMissions.inc"
};

tMISSION L7_ClankStealth_Missions[2] = {
#include "data_inc/L7_ClankStealth_Missions.inc"
};

tMISSION L7_Gadgetbot_Missions[2] = {
#include "data_inc/L7_Gadgetbot_Missions.inc"
};

tMISSION L7_RatchetArena_Missions[2] = {
#include "data_inc/L7_RatchetArena_Missions.inc"
};

tMISSION L8_GiantClank_Missions[1] = {
#include "data_inc/L8_GiantClank_Missions.inc"
};

tMISSION L8_Graveyard_Missions[1] = {
#include "data_inc/L8_Graveyard_Missions.inc"
};

tMISSION L8_Qwark_Missions[1] = {
#include "data_inc/L8_Qwark_Missions.inc"
};

tMISSION L9_DamChase_Missions[3] = {
#include "data_inc/L9_DamChase_Missions.inc"
};

tMISSION L9_QwarkDam_Missions[1] = {
#include "data_inc/L9_QwarkDam_Missions.inc"
};

tMISSION L9_RactchetEscape_Missions[2] = {
#include "data_inc/L9_RactchetEscape_Missions.inc"
};

tMISSION Lvl_TreehouseMissions[1] = {
#include "data_inc/Lvl_TreehouseMissions.inc"
};

f32 MOLOTOV_RELEASE_HEIGHT[2] = {
#include "data_inc/MOLOTOV_RELEASE_HEIGHT.inc"
};

u8 SCRNPROMPTQ_G_quitGameOnExit[4] = {0}; /* SCRNPROMPTQ_G_quitGameOnExit */

/* Flag, texts, pictures and level of each skill point. */
SkillPointInfo SCRNSKILLPOINT_info[65] = {
#include "data_inc/SCRNSKILLPOINT_info.inc"
};

/* Steps of the quick select ring in one radian. */
f32 _16QuickSelectStruc$InvSlotStepRadian[1] = {
#include "data_inc/_16QuickSelectStruc$InvSlotStepRadian.inc"
};

/* Exception frame records of one object file. */
u32 _GLOBAL_$F$__default_terminate[] = {
#include "data_inc/_GLOBAL_$F$__default_terminate.inc"
};

/* Number of the constructors, their addresses and a closing zero. */
u32 __CTOR_LIST__[] = {
#include "data_inc/__CTOR_LIST__.inc"
};

u32 __DTOR_LIST__[] = {
#include "data_inc/__DTOR_LIST__.inc"
};

/* Which error handling the mathematics library uses. */
s32 __fdlib_version[2] = {
#include "data_inc/__fdlib_version.inc"
};

/* Double value. */
u64 __infinity[1] = {
#include "data_inc/__infinity.inc"
};

CallbackAddress __terminate_func[1] = {
#include "data_inc/__terminate_func.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z11ApeLightSet[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z11ApeLightSet.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z11ApeSkeleton[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z11ApeSkeleton.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z14ApeSkeletonDef[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z14ApeSkeletonDef.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Z17ApeAnimCompositor[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z17ApeAnimCompositor.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglSimplePtl[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglSimplePtl.inc"
};

VirtualEntry _vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglStaticPtl[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Zt11ApeTRingBuf1Z12AglStaticPtl.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z11AglIPtlInit[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z11AglIPtlInit.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z11AglPtlMover[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z11AglPtlMover.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z12AglPtlUVAnim[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z12AglPtlUVAnim.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z13AglPtlRotator[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z13AglPtlRotator.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z16AglPtlColorTable[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z16AglPtlColorTable.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z16AglPtlScaleTable[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z16AglPtlScaleTable.inc"
};

VirtualEntry _vt$t21AglTSimpleResourceMgr1Z17AglPtlConstrainer[3] = {
#include "data_inc/_vt$t21AglTSimpleResourceMgr1Z17AglPtlConstrainer.inc"
};

HUD_BoundingBox16 aBox[1] = {
#include "data_inc/aBox.inc"
};

s32 block32[32] = {
#include "data_inc/block32.inc"
};

s32 block4[32] = {
#include "data_inc/block4.inc"
};

s32 block8[32] = {
#include "data_inc/block8.inc"
};

/* Emitter above the head of the target of a storm. */
DUST_ConeEmitter cloudEmitter[1] = {
#include "data_inc/cloudEmitter.inc"
};

u32 colour[1] = {
#include "data_inc/colour.inc"
};

s32 columnByte4[128] = {
#include "data_inc/columnByte4.inc"
};

s32 columnByte8[64] = {
#include "data_inc/columnByte8.inc"
};

s32 columnWord32[16] = {
#include "data_inc/columnWord32.inc"
};

s32 columnWord4[256] = {
#include "data_inc/columnWord4.inc"
};

s32 columnWord8[128] = {
#include "data_inc/columnWord8.inc"
};

/* Registers of each channel. */
DataAddress dch[10] = {
#include "data_inc/dch.inc"
};

/* Allows the manipulators to change the animated bones. */
u8 doManip[8] = {
#include "data_inc/doManip.inc"
};

/* Number of the movie that plays, for its subtitles. */
s32 gCurrentVideoId[1] = {
#include "data_inc/gCurrentVideoId.inc"
};

/* Level whose subtitles belong to the movie. */
s32 gCurrentVideoLevel[1] = {
#include "data_inc/gCurrentVideoLevel.inc"
};

/* Number of mesh resources in use. */
u32 gENG_nResources[1] = {0}; /* gENG_nResources */

u32 gHealthBarColor[1] = {
#include "data_inc/gHealthBarColor.inc"
};

GadgetLevel g_BoxBreaker0[1] = {
#include "data_inc/g_BoxBreaker0.inc"
};

u8 g_CheatTurnGameHudOff[1] = {0}; /* g_CheatTurnGameHudOff */

u32 g_CurrentAmbientColor[1] = {
#include "data_inc/g_CurrentAmbientColor.inc"
};

u32 g_CurrentDynamicColor[1] = {
#include "data_inc/g_CurrentDynamicColor.inc"
};

u8 g_CurrentSubtitleIgnoreTextColoring[4] = {0}; /* g_CurrentSubtitleIgnoreTextColoring */

/* Lists of the registered effects. */
DataAddress g_EffectMan_Internal[2] = {0}; /* g_EffectMan_Internal */

/* Material of the two cylinders of the beam. */
u32 g_GCLaser_beamMat[1] = {
#include "data_inc/g_GCLaser_beamMat.inc"
};

s32 g_GameId[1] = {0}; /* g_GameId */

/* Weapon that the player holds when the pause ends. */
u32 g_GameToPauseData[1] = {0}; /* g_GameToPauseData */

u32 g_HIRES_FrameToSave[1] = {0}; /* g_HIRES_FrameToSave */

u8 g_HIRES_SSMODE[SIZE_g_HIRES_SSMODE] = {0}; /* g_HIRES_SSMODE */

u32 g_HIRES_useSequentialFilenames[1] = {
#include "data_inc/g_HIRES_useSequentialFilenames.inc"
};

GadgetLevel g_Hypershot0[1] = {
#include "data_inc/g_Hypershot0.inc"
};

GadgetLevel g_JetBoots0[1] = {
#include "data_inc/g_JetBoots0.inc"
};

GadgetLevel g_KickBlast0[1] = {
#include "data_inc/g_KickBlast0.inc"
};

GadgetLevel g_KickSplosion0[1] = {
#include "data_inc/g_KickSplosion0.inc"
};

char g_LocDbaseBadFormat[24] = {
#include "data_inc/g_LocDbaseBadFormat.inc"
};

char g_LocDbaseNotInited[16] = {
#include "data_inc/g_LocDbaseNotInited.inc"
};

GadgetLevel g_MapOMatic0[1] = {
#include "data_inc/g_MapOMatic0.inc"
};

f32 g_MarkerX[1] = {0}; /* g_MarkerX */

f32 g_MarkerY[1] = {0}; /* g_MarkerY */

s32 g_McpId[1] = {0}; /* g_McpId */

s32 g_MyMsgBoxId[1] = {0}; /* g_MyMsgBoxId */

s32 g_NextLevel[] = {
#include "data_inc/g_NextLevel.inc"
};

GadgetLevel g_NoneDef0[1] = {
#include "data_inc/g_NoneDef0.inc"
};

u32 g_PAUSEMENU_WidgetHackColor[1] = {
#include "data_inc/g_PAUSEMENU_WidgetHackColor.inc"
};

u8 g_PUHV_TestMe[4] = {0}; /* g_PUHV_TestMe */

/* Center of the glow of a health pickup. */
Vec4 g_PUHV_ofs[1] = {
#include "data_inc/g_PUHV_ofs.inc"
};

/* Axis that each trail glow turns around. */
Vec3 g_PUHV_trail_axis[5] = {
#include "data_inc/g_PUHV_trail_axis.inc"
};

/* Place of each trail glow. */
Vec4 g_PUHV_trail_ofs[5] = {
#include "data_inc/g_PUHV_trail_ofs.inc"
};

u32 g_StaticDirectionalLights[1] = {0}; /* g_StaticDirectionalLights */

u32 g_StaticPointLights[1] = {0}; /* g_StaticPointLights */

GadgetLevel g_Sunglasses0[1] = {
#include "data_inc/g_Sunglasses0.inc"
};

GadgetLevel g_SuperKick0[1] = {
#include "data_inc/g_SuperKick0.inc"
};

/* Next free byte of the reusable text buffer. */
TextAddress g_TextBuffAllocCounter[1] = {
#include "data_inc/g_TextBuffAllocCounter.inc"
};

s32 g_TheirMsgBoxId[1] = {0}; /* g_TheirMsgBoxId */

char g_UndefString[16] = {
#include "data_inc/g_UndefString.inc"
};

/* Frame that the next voice waits for. */
u32 g_VOLockoutUntilFrame[1] = {0}; /* g_VOLockoutUntilFrame */

u32 g_VRAM_ClearColor[1] = {
#include "data_inc/g_VRAM_ClearColor.inc"
};

GadgetLevel g_VacuumDef0[1] = {
#include "data_inc/g_VacuumDef0.inc"
};

GadgetLevel g_WP_Crystallix0[1] = {
#include "data_inc/g_WP_Crystallix0.inc"
};

GadgetLevel g_WP_FireBomb0[1] = {
#include "data_inc/g_WP_FireBomb0.inc"
};

GadgetLevel g_WP_TripleWave0[1] = {
#include "data_inc/g_WP_TripleWave0.inc"
};

GadgetLevel g_WP_WildBurst0[1] = {
#include "data_inc/g_WP_WildBurst0.inc"
};

f32 g_ZoomFactor[1] = {
#include "data_inc/g_ZoomFactor.inc"
};

f32 g_ZoomSpeed[1] = {
#include "data_inc/g_ZoomSpeed.inc"
};

s32 g_aMGConcrete_ribbonSys[2] = {
#include "data_inc/g_aMGConcrete_ribbonSys.inc"
};

s32 g_aReaperSpike_ribbonSys[1] = {
#include "data_inc/g_aReaperSpike_ribbonSys.inc"
};

s32 g_aTyranoid_SuperRoll_FresnelVertCount[1] = {
#include "data_inc/g_aTyranoid_SuperRoll_FresnelVertCount.inc"
};

s32 g_aTyranoid_SuperRoll_SphereDrawMaterial[1] = {
#include "data_inc/g_aTyranoid_SuperRoll_SphereDrawMaterial.inc"
};

/* Where the laser of the beacon starts, from the beacon. */
Vec3 g_althb_offset[1] = {
#include "data_inc/g_althb_offset.inc"
};

u32 g_analogToDpadButtonsPressed[1] = {0}; /* g_analogToDpadButtonsPressed */

u32 g_analogToDpadContinouslyPressedMask[1] = {0}; /* g_analogToDpadContinouslyPressedMask */

u8 g_bRenderPlayerShadow[] = {
#include "data_inc/g_bRenderPlayerShadow.inc"
};

u32 g_bgtex[1] = {0}; /* g_bgtex */

u32 g_bgtexid[1] = {0}; /* g_bgtexid */

u8 g_cam_HasBeenUpdated[3] = {0}; /* g_cam_HasBeenUpdated */

/* Camera system whose view is shown. */
s32 g_cam_displaySystemID[1] = {0}; /* g_cam_displaySystemID */

u8 g_cam_updatedThisFrame[1] = {0}; /* g_cam_updatedThisFrame */

/* Frames that a subtitle stays for each character. */
f32 g_cpf[1] = {
#include "data_inc/g_cpf.inc"
};

/* Object of the player's vehicle. */
MobyAddress g_cvPMoby[SIZE_g_cvPMoby] = {0}; /* g_cvPMoby */

f32 g_cvSpeedBrake[1] = {
#include "data_inc/g_cvSpeedBrake.inc"
};

f32 g_cvSpeedMax[1] = {
#include "data_inc/g_cvSpeedMax.inc"
};

f32 g_cvhWallDamageAmount[2] = {
#include "data_inc/g_cvhWallDamageAmount.inc"
};

u8 g_debug_hideHud[SIZE_g_debug_hideHud] = {0}; /* g_debug_hideHud */

SpringParamsSlot g_default_spring_params[1] = {
#include "data_inc/g_default_spring_params.inc"
};

/* Width of a coarse cell of the dynamic grid. */
f32 g_dg_coarseGridWidth[1] = {
#include "data_inc/g_dg_coarseGridWidth.inc"
};

u32 g_extraRamNotAllocated[1] = {0}; /* g_extraRamNotAllocated */

/* Update of the effects of each form of flying car. */
CallbackAddress g_fce_effectCallbacks[16] = {
#include "data_inc/g_fce_effectCallbacks.inc"
};

/* Setup of the effects of each form of flying car. */
CallbackAddress g_fce_effectCallbacksRegister[16] = {
#include "data_inc/g_fce_effectCallbacksRegister.inc"
};

FlyingCarJetEmitter g_fce_generica_jetFireEmitter[1] = {
#include "data_inc/g_fce_generica_jetFireEmitter.inc"
};

FlyingCarJetEmitter g_fce_gondola_jetFireEmitter[1] = {
#include "data_inc/g_fce_gondola_jetFireEmitter.inc"
};

/* Signatures of the flying car forms. */
u32 g_fcs_formSigs[16] = {
#include "data_inc/g_fcs_formSigs.inc"
};

u32 g_fontId[2] = {0}; /* g_fontId */

GadgetLevel g_fountainPen0[1] = {
#include "data_inc/g_fountainPen0.inc"
};

u32 g_frameCount[1] = {0}; /* g_frameCount */

/* Emitter of the dripping fire at the nozzle. */
DRIPPYFIRE_ConeEmitter g_ftDFemitter[1] = {
#include "data_inc/g_ftDFemitter.inc"
};

s32 g_ftFlashMat1[1] = {
#include "data_inc/g_ftFlashMat1.inc"
};

s32 g_ftFlashMat2[1] = {
#include "data_inc/g_ftFlashMat2.inc"
};

s32 g_ftFlashMat3[1] = {
#include "data_inc/g_ftFlashMat3.inc"
};

s32 g_ftFlashMat4[1] = {
#include "data_inc/g_ftFlashMat4.inc"
};

u32 g_ftGlowMat1[1] = {
#include "data_inc/g_ftGlowMat1.inc"
};

u8 g_ftShouldAddCallback[4] = {
#include "data_inc/g_ftShouldAddCallback.inc"
};

s32 g_gbc_last_bolt_reward[1] = {0}; /* g_gbc_last_bolt_reward */

GCSLETTER_Config g_gcsletter_defaultConfig[1] = {
#include "data_inc/g_gcsletter_defaultConfig.inc"
};

GCSMEGAROCK_Config g_gcsmegaRock_defaultConfig[1] = {
#include "data_inc/g_gcsmegaRock_defaultConfig.inc"
};

GcsSoundSource g_gcssound_sourceConfig[42] = {
#include "data_inc/g_gcssound_sourceConfig.inc"
};

/* Screen flash of the mega blaster. */
FLASH_EmitterConfig g_gqbFlashConfig[1] = {
#include "data_inc/g_gqbFlashConfig.inc"
};

HEALTHUP_FX g_healthup_fx[1] = {
#include "data_inc/g_healthup_fx.inc"
};

HealthupEffectOffset g_healthup_fx_ofs_clank[1] = {
#include "data_inc/g_healthup_fx_ofs_clank.inc"
};

HealthupEffectOffset g_healthup_fx_ofs_ratchet[1] = {
#include "data_inc/g_healthup_fx_ofs_ratchet.inc"
};

Vec4 g_hookshot_fx_ofs[1] = {
#include "data_inc/g_hookshot_fx_ofs.inc"
};

u32 g_iconId[256] = {0}; /* g_iconId */

/* Icon that the sprite test draws. */
s32 g_iconIdCop[2] = {0}; /* g_iconIdCop */

Matrix g_identityMatrix[1] = {
#include "data_inc/g_identityMatrix.inc"
};

Matrix3Block g_identityMatrix3[1] = {
#include "data_inc/g_identityMatrix3.inc"
};

Matrix43 g_identityMatrix43[1] = {
#include "data_inc/g_identityMatrix43.inc"
};

FireSmokeConfig g_kudzuFlameConfig[1] = {
#include "data_inc/g_kudzuFlameConfig.inc"
};

GCS_FIRESMOKE_SphereEmitter g_kudzuFlameEmitter[1] = {
#include "data_inc/g_kudzuFlameEmitter.inc"
};

GcsFireSmokeMotionSlot g_kudzuFlameGroupConfig[1] = {
#include "data_inc/g_kudzuFlameGroupConfig.inc"
};

s32 g_loadProgress[2] = {0}; /* g_loadProgress */

/* The flight repeats a part of its path until the mega rocks are gone. */
u8 g_looping[3] = {0}; /* g_looping */

/* Textures of the random bolts. */
s32 g_mRandomBoltTex[8] = {
#include "data_inc/g_mRandomBoltTex.inc"
};

s32 g_magna_cam_trans[1] = {0}; /* g_magna_cam_trans */

f32 g_magna_cam_trans_max[1] = {
#include "data_inc/g_magna_cam_trans_max.inc"
};

PLAYER_GROUND_MOVES g_magna_gnd_move_spds[2] = {
#include "data_inc/g_magna_gnd_move_spds.inc"
};

GadgetLevel g_moneyClip0[1] = {
#include "data_inc/g_moneyClip0.inc"
};

u32 g_nStaticDirectionalLights[1] = {0}; /* g_nStaticDirectionalLights */

u32 g_nStaticPointLights[1] = {0}; /* g_nStaticPointLights */

u32 g_nwsElbowJoint[2] = {
#include "data_inc/g_nwsElbowJoint.inc"
};

DataAddress g_outOfAmmoSound[1] = {0}; /* g_outOfAmmoSound */

DataAddress g_pActivePlayer[1] = {0}; /* g_pActivePlayer */

DataAddress g_pAmmoPickupSound[1] = {0}; /* g_pAmmoPickupSound */

CallbackAddress g_pCallback[1] = {0}; /* g_pCallback */

DataAddress g_pCallbackAt[1] = {0}; /* g_pCallbackAt */

/* Planes that bound what is drawn. */
DataAddress g_pCurrentClipPlanes[1] = {0}; /* g_pCurrentClipPlanes */

MobyAddress g_pFirstGadgetTarget[1] = {0}; /* g_pFirstGadgetTarget */

MobyAddress g_pFirstTether[1] = {0}; /* g_pFirstTether */

/* End of the targets. */
MobyAddress g_pLastGadgetTarget[1] = {0}; /* g_pLastGadgetTarget */

DataAddress g_pLastInitPlayer[1] = {0}; /* g_pLastInitPlayer */

/* End of the tethers of the level. */
MobyAddress g_pLastTether[1] = {0}; /* g_pLastTether */

/* State shared by the boot program and the level modules. */
DataAddress g_pMcpGlobals[1] = {0}; /* g_pMcpGlobals */

DataAddress g_pSkeletonInfo[1] = {0}; /* g_pSkeletonInfo */

DataAddress g_pWadBuffer[1] = {0}; /* g_pWadBuffer */

/* Particle whose update runs; cleared when the particle has to be removed. */
DataAddress g_part_updatingPar[1] = {0}; /* g_part_updatingPar */

s32 g_phonebooth_floorMat[1] = {
#include "data_inc/g_phonebooth_floorMat.inc"
};

DECAL_CircleVolume g_scorchMark_defaultCircleVolume[1] = {
#include "data_inc/g_scorchMark_defaultCircleVolume.inc"
};

DECAL_CSRampConfig g_scorchMark_defaultRampConfig[1] = {
#include "data_inc/g_scorchMark_defaultRampConfig.inc"
};

/* Table of the checksum that makes signatures of names. */
u32 g_signatureTable[256] = {
#include "data_inc/g_signatureTable.inc"
};

u32 g_skillPointsCompleted[1] = {0}; /* g_skillPointsCompleted */

u8 g_tbcDisplayHelpMessage[4] = {0}; /* g_tbcDisplayHelpMessage */

u32 g_testDamReduct[1] = {0}; /* g_testDamReduct */

/* Switch that makes a health pickup burst. */
u8 g_testme[4] = {0}; /* g_testme */

u32 g_tweak_gcp_stunned_hits[1] = {
#include "data_inc/g_tweak_gcp_stunned_hits.inc"
};

u32 g_tweak_gcp_stunned_hits_replay[1] = {
#include "data_inc/g_tweak_gcp_stunned_hits_replay.inc"
};

f32 g_tweak_gcsworld_fadeInDist[1] = {
#include "data_inc/g_tweak_gcsworld_fadeInDist.inc"
};

f32 g_tweak_gcsworld_fog_farDist[1] = {
#include "data_inc/g_tweak_gcsworld_fog_farDist.inc"
};

u32 g_vcc_ringCount[1] = {0}; /* g_vcc_ringCount */

MobyAddress g_vsPCurrentSection[1] = {0}; /* g_vsPCurrentSection */

/* Speed below which the vehicle counts as stopped at the end. */
f32 g_vse_EndingStopSpeed[1] = {
#include "data_inc/g_vse_EndingStopSpeed.inc"
};

/* Damage of each weapon and level. */
DamageInfo g_weaponstats_damageInfo[299] = {
#include "data_inc/g_weaponstats_damageInfo.inc"
};

VectorSlot g_zeroVec3[1] = {0}; /* g_zeroVec3 */

Vec4 g_zeroVec4[1] = {
#include "data_inc/g_zeroVec4.inc"
};

f32 g_zoomInMax[1] = {
#include "data_inc/g_zoomInMax.inc"
};

f32 g_zoomInMin[1] = {
#include "data_inc/g_zoomInMin.inc"
};

DataAddress gxglShaderProfilesTable[28] = {
#include "data_inc/gxglShaderProfilesTable.inc"
};

/* Syllable shape by vowel, without and with a final consonant. */
HangulVowelLayout hangul_shape[21] = {
#include "data_inc/hangul_shape.inc"
};

/* Letter of each initial consonant of a syllable. */
u8 jamo_c1[24] = {
#include "data_inc/jamo_c1.inc"
};

/* Glyph of each initial consonant. */
u8 jamo_c1_to_index[32] = {
#include "data_inc/jamo_c1_to_index.inc"
};

/* Letter of each final consonant of a syllable. */
u8 jamo_c2[32] = {
#include "data_inc/jamo_c2.inc"
};

/* Glyph of each final consonant. */
u8 jamo_c2_to_index[32] = {
#include "data_inc/jamo_c2_to_index.inc"
};

/* Letter of each vowel of a syllable. */
u8 jamo_v[24] = {
#include "data_inc/jamo_v.inc"
};

/* Glyph of each vowel. */
u8 jamo_v_to_index[56] = {
#include "data_inc/jamo_v_to_index.inc"
};

/* Frames left in which a cover hides the level. */
u32 m_updateDeferFrames[1] = {
#include "data_inc/m_updateDeferFrames.inc"
};

/* Variables of the game that the save files keep. */
DataAddress pGV[1] = {0}; /* pGV */

u8 s_1bitAlphaMethod[15] = {0}; /* s_1bitAlphaMethod */

DataAddress s_pIgnoreShrubData[1] = {0}; /* s_pIgnoreShrubData */

DataAddress s_pIgnoreTieData[1] = {0}; /* s_pIgnoreTieData */

u8 s_sanzNumHotSpots[1] = {0}; /* s_sanzNumHotSpots */

u32 s_totalIgnoreFiles[1] = {0}; /* s_totalIgnoreFiles */

u8 s_zfailMode[1] = {0}; /* s_zfailMode */

DataAddress sn_frame_table[] = {
#include "data_inc/sn_frame_table.inc"
};

/* Center and axis directions. */
Vec3 testPoints[7] = {
#include "data_inc/testPoints.inc"
};

/* Scroll of the texture of a teleport. */
f32 uOffset[1] = {0}; /* uOffset */

/* Number of lit dots of each character. */
s32 visibilityCountsTable[64] = {0}; /* visibilityCountsTable */

/* Which dots of each character are lit, one byte for each dot. */
u8 visibilityTable[2304] = {
#include "data_inc/visibilityTable.inc"
};
