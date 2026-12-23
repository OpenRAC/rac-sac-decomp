# Matching level bodies held back

These 245 functions (391,628 bytes) have a C source that links exactly at every
placement, but the source is not in the repository: it needs a form that the
project does not accept, or not without the maintainer's agreement. In almost
all of them the retail code itself performs the operation, so the source states
what the program does.

On 2026-12-22 the maintainer accepted a redundant operation that the retail
code itself performs (`AGENTS.md`, "Source methods of the sibling projects").
A function held back only for that reason can now be added, once its source is
reviewed against both conditions. A function held back for another reason, such
as the origin of a library text, still needs its own decision.

The third column names the form. It was sorted by keywords from the review
notes and is a guide, not a measurement; one function can have several forms.

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_L16_165C28` | 29,724 | dead counter or const assignment in a static initialiser |
| `func_L09_183AE8` | 28,904 | dead counter or const assignment in a static initialiser |
| `func_L03_185C48` | 28,352 | dead counter or const assignment in a static initialiser |
| `func_L14_1855D8` | 27,936 | dead counter or const assignment in a static initialiser |
| `func_L21_17F560` | 23,824 | dead counter or const assignment in a static initialiser |
| `func_L01_174BB0` | 22,108 | dead counter or const assignment in a static initialiser |
| `func_L01_046820` | 6,076 | value overwritten before a read; value never read |
| `Level08Turret_Update__FP4Mobyf` | 5,380 | value overwritten before a read |
| `COL_CheckTriAABBClsn__FRC15ColFileTrianglePC4VEC3T1` | 4,552 | repeated or always-true test; value overwritten before a read; value never read |
| `HOOKSHOT_UpdateSubstates__FP7RATCHET` | 4,292 | value never read |
| `SpaceLemon_Update__FP4Mobyf` | 3,880 | value overwritten before a read |
| `DUST_EmitWaveInRing__FiUiPC16DUST_WaveEmitterPC4VEC3f_L01` | 3,736 | value overwritten before a read |
| `ShardGun_Collision__FP4MobyPC4VEC3T1fff17WEAPSTAT_DamageIDb` | 3,732 | value never read |
| `WaterSpout_EmitStreak__FP24WaterSpoutCirclesEmitterPC22WaterSpoutStreakConfigUii` | 3,516 | value overwritten before a read |
| `ShockRocketShot_Update__FP4Mobyf` | 3,200 | equal branches |
| `EmitParticles__FP19PAR_SystemIdOrGroupPC22SmokeMovingConeEmitteriff` | 3,136 | value never read |
| `EmitParticles__FP19PAR_SystemIdOrGroupPC16SmokeConeEmitteriff` | 3,008 | value never read |
| `Arena2CartKnives_Update__FP4Mobyf` | 2,928 | value overwritten before a read; value never read |
| `Arena3SentryTurret_UpdateFire__FP4Mobyf` | 2,636 | value overwritten before a read |
| `MAGNABOOTS_UpdateSubstates__FP7RATCHET` | 2,580 | value never read |
| `CardWeaponEvent_Update__FP4Mobyf` | 2,564 | value overwritten before a read |
| `CardWeaponEvent2_Update__FP4Mobyf` | 2,544 | value overwritten before a read |
| `SuckCannonManager_Update__FP4Mobyf` | 2,528 | value never read |
| `ZillaBotNinja_Update__FP4Mobyf` | 2,348 | value overwritten before a read; value never read |
| `PAR_UpdateAndTesselate__F10DRAW_LayerT0b` | 2,168 | repeated or always-true test; value overwritten before a read; value never read |
| `func_FE_042490` | 2,140 | equal branches; repeated or always-true test |
| `Lvl02Sign_Update__FP4Mobyf` | 2,136 | value never read |
| `BlasterShot_DrawBulletFlash__FP4Moby` | 2,124 | repeated or always-true test |
| `Spore_Update__FP4Mobyf` | 2,088 | repeated or always-true test |
| `BlasterShot_Update__FP4Mobyf` | 2,088 | value never read |
| `EnemyJetSki_UpdateFire__FP4Moby20VehicleFormationFire` | 2,088 | equal branches; value overwritten before a read |
| `Update__12GBM_Teleportf` | 2,084 | value overwritten before a read; value never read |
| `Update__24MaceGladiator_ChargeSlamf` | 2,080 | repeated or always-true test |
| `DamPowerup_Update__FP4Mobyf` | 2,060 | value overwritten before a read; value never read |
| `KudzuEye_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 2,052 | value never read |
| `ZillaBotCapacitor_Update__FP4Mobyf` | 2,024 | value overwritten before a read |
| `SkierLaser_Update__FP4Mobyf` | 1,980 | value never read |
| `KudzuTentacleScene_Update__FP4Mobyf` | 1,928 | value overwritten before a read |
| `BOLTCRANK_UpdateSubstates__FP7RATCHET` | 1,848 | repeated or always-true test |
| `ZillaBotWave_Update__FP4Mobyf` | 1,776 | repeated or always-true test |
| `HideObject_Update__FP4Mobyf` | 1,764 | repeated or always-true test |
| `HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX` | 1,760 | value never read |
| `FlameThrowerPenFireball_Update__FP4Mobyf` | 1,744 | equal branches; value never read |
| `DoSmoke__14AcidFoodSplash` | 1,736 | equal branches; repeated or always-true test |
| `Skier_UpdateTorso__FP4Moby20VehicleFormationFire` | 1,728 | equal branches |
| `Lvl01Timing09_Update__FP4Mobyf` | 1,632 | repeated or always-true test |
| `DanceArmorEvent_Update__FP4Mobyf` | 1,592 | equal branches; value overwritten before a read |
| `RATCHET_PreState__FP7RATCHET` | 1,584 | equal branches |
| `Lvl04Gondola_SpawnAutonomous__FP5CurveffbP4MobyUiT3UiP7TriggerfT3T4_L10` | 1,564 | value overwritten before a read; value never read |
| `HUD_Update__Fv_L01` | 1,560 | repeated or always-true test; value never read |
| `TubeLeak_DrawWaterTop__FP4Mobyf` | 1,544 | value never read |
| `Update__21SensorDogState_Attackf` | 1,536 | equal branches; repeated or always-true test; value overwritten before a read |
| `PowerupHealth_UpdateSphereEffect__FP4Moby` | 1,504 | repeated or always-true test |
| `Chuunin_Init__FP4Moby` | 1,488 | repeated or always-true test; value never read |
| `WEAPON_Update__FP6PLAYERf` | 1,428 | equal branches; repeated or always-true test |
| `ArenaSteamyAcid_DoPour__FP4Moby` | 1,404 | repeated or always-true test |
| `ClankShip_Update__FP4Mobyf` | 1,404 | repeated or always-true test |
| `DamStampede_Update__FP4Mobyf` | 1,320 | value never read |
| `CFG_WriteField__FPcR8CfgField` | 1,308 | value overwritten before a read; value never read |
| `Update__20AmoeboidSmall_Buddedf` | 1,296 | value overwritten before a read |
| `PowerupHealthVehicle_UpdateSphereEffect__FP4Moby` | 1,296 | repeated or always-true test |
| `GCS_RewardInit__Fv` | 1,280 | value overwritten before a read |
| `ShockRocketShot_TrackTarget__FP4Mobyf` | 1,260 | equal branches; value overwritten before a read; value never read |
| `Update__25ArenaAmoeboidSmall_Buddedf` | 1,256 | repeated or always-true test; value overwritten before a read |
| `SCRNMODVENDOR_Render__Fv` | 1,204 | equal branches |
| `Update__15TakeDownAttemptf` | 1,188 | value overwritten before a read; value never read |
| `ArenaTeleportTrap_Update__FP4Mobyf` | 1,176 | repeated or always-true test |
| `Level06Box_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3T2fii20Level06BoxCollFilteriUib` | 1,176 | value never read |
| `PostAnimCallback__11StaticTrailP4Moby` | 1,156 | repeated or always-true test; value never read |
| `HUD3DHEALTHBAR_Render__Fv` | 1,140 | value never read |
| `Update__20AmoeboidSmall_Spewedf` | 1,120 | value overwritten before a read |
| `CrystalGroundShard_Damage__FP4Moby` | 1,108 | equal branches; repeated or always-true test |
| `AmoeboidSmall_Spew__FP4MobyPC4VEC3T1P8NavigateT0N20bT7Ui_L16` | 1,096 | value overwritten before a read |
| `GasTrapController_DrawFog__FP4Moby` | 1,088 | equal branches; repeated or always-true test |
| `Update__21GadgetBotControlStackf` | 1,076 | value never read |
| `AmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0N20bT7UiT7_L16` | 1,076 | value overwritten before a read |
| `Update__15AlertSuspiciousf` | 1,072 | value overwritten before a read |
| `CLANK_UpdateHeadTurn__FP5CLANK` | 1,060 | repeated or always-true test |
| `Update__25ArenaAmoeboidSmall_Spewedf` | 1,056 | value overwritten before a read |
| `RATCHET_Reset__FP6PLAYER` | 1,056 | value never read |
| `lvl01ForceField_Update__FP4Mobyf` | 1,040 | value overwritten before a read |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | value never read |
| `Evaluate__19ApeAnimPlayAnimNodef` | 1,028 | equal branches |
| `DamPowerup_UpdateType__FP8MobyType` | 1,024 | value overwritten before a read; value never read |
| `Update__16ArenaWindUpMeleef` | 1,020 | repeated or always-true test; value never read |
| `Nefarious_Init__FP4Moby` | 1,020 | value overwritten before a read |
| `GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b` | 1,016 | repeated or always-true test |
| `Initialize__16AglRenderListMgr` | 1,004 | value never read |
| `Update__20CasinoGuard_GoToPostf` | 992 | value overwritten before a read |
| `EnemyController_RecomputeAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4` | 988 | value never read |
| `HoloMonocleMark_Update__FP4Mobyf` | 984 | repeated or always-true test |
| `Update__18OperaAlienLargeBudf` | 972 | value overwritten before a read |
| `ChangeSubstate__18JackState_WalkPathUi` | 968 | value overwritten before a read |
| `Lvl02Bridge_Update__FP4Mobyf` | 968 | value overwritten before a read |
| `Evaluate__18ApePointMassSolverif` | 964 | empty loop |
| `IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f` | 964 | value never read |
| `Level06LabController_FirstUpdate__FP4Moby` | 964 | equal branches; repeated or always-true test |
| `ShockRocketShotGroundFX_Init__FP4Moby` | 948 | repeated or always-true test; value overwritten before a read |
| `DUST_EmitWaveInCircle__FiUiPC16DUST_WaveEmitterPC4VEC3f` | 944 | value overwritten before a read |
| `ZillaBotNinja_Spawn__FP4VEC3bT1_L05` | 940 | value overwritten before a read |
| `SCRNMP_IGSAVE_Update__Fv` | 920 | equal branches |
| `Update__24BoltThief_FallIntoCombatf` | 912 | value overwritten before a read |
| `Update__17ArenaMoveAndFightf` | 912 | equal branches |
| `__24AglPostProcContainerBase` | 904 | value overwritten before a read |
| `PLAYER_UpdateGroundNormal__FP6PLAYER` | 904 | value overwritten before a read |
| `GiantQwarkBlaster_Update__FP4Mobyf` | 900 | repeated or always-true test |
| `DogBee_Spawn__FPC4VEC3P7MATRIX4_L31` | 896 | equal branches; value overwritten before a read |
| `Reflect__25SentryTurret02ShotContentP4MobyPC4VEC3N22` | 860 | value overwritten before a read |
| `ShardGunShot_SpawnAtDist__FP4MobyPC4VEC3T1fffUib_L03` | 848 | equal branches; value overwritten before a read |
| `SCRNOPTSTARTUP_Update__Fv` | 836 | equal branches |
| `SCRNOLDSAV_Update__Fv` | 832 | equal branches |
| `UpdateFireSubstate__19ExpatState_EngagingP4Moby` | 828 | equal branches; repeated or always-true test |
| `OperaMothra_DrawStrings__F10DRAW_LayerPv` | 828 | value never read |
| `Create__14AglVtxDeclBasePQ33IFF7SubMesh7VtxDeclUib` | 820 | repeated or always-true test; value never read |
| `Begin__23KingpinState_FollowJack` | 816 | value overwritten before a read |
| `Lvl01Timing02_UpdateLaserField__FP4Moby` | 804 | value never read |
| `func_L01_02BE88` | 792 | value never read |
| `Lvl01Timing01_UpdateLaserField__FP4MobyPC4VEC3T1` | 784 | value never read |
| `SRS_ShockMoby__FP4MobyT0Sc` | 772 | equal branches; repeated or always-true test; value overwritten before a read |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | value never read |
| `LWMODEL_FileCreateFromPart__FP12LWMODEL_FilePC10ApeGeomDefi` | 744 | repeated or always-true test; value overwritten before a read |
| `Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER` | 740 | value stored again unchanged |
| `func_L01_02AF60` | 712 | value never read |
| `HandleDamage__19ArenaAmoeboidPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby` | 700 | repeated or always-true test |
| `GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4` | 696 | value overwritten before a read |
| `GuardLaser_Init__FP4Moby` | 688 | repeated or always-true test |
| `func_L03_146B50` | 688 | value overwritten before a read |
| `ANIM_AddSecondary__FP4MobyP14ANIM_Secondary` | 680 | value never read |
| `WeaponPickup_GiveWeapon__FP4Moby` | 660 | value overwritten before a read |
| `RemoveFirstElement__t12ApeFixedList1Z10MCMgrState` | 648 | value overwritten before a read |
| `ZillaBotWave_CreateWedgeEdge__FP4Mobyb` | 644 | value overwritten before a read; value never read |
| `AcidFountain_Update__FP4Mobyf` | 620 | value never read |
| `Spore_Init__FP4Moby` | 616 | value overwritten before a read |
| `Reflect__26CactusPirateBigShotContentP4MobyPC4VEC3N22` | 616 | value overwritten before a read |
| `Lvl07Pipe_CheckForClank__FP4Moby` | 612 | repeated or always-true test; value never read |
| `RATCHET_UpdateTargets__FP6PLAYER` | 596 | value overwritten before a read |
| `ANIM_GetParentBoneMatrix__FPC4MobyUib` | 596 | repeated or always-true test; value overwritten before a read |
| `Lvl07Elevator_Init__FP4Moby` | 588 | value overwritten before a read; value never read |
| `Update__9PirateFlyf` | 588 | value never read |
| `OperaMothra_FlapWings__FP4Moby` | 588 | value overwritten before a read |
| `DanceRose_CountessRoseOnClank__FP4MobyT0` | 588 | value overwritten before a read |
| `SCRNQUICKSEL_QuickSelUpdate__FPC14ControllerDataUi` | 560 | repeated or always-true test; value never read |
| `RLE_UpdateDecompress__FP8RLE_DataUi` | 552 | repeated or always-true test |
| `Dump__14AglTextureBasei` | 544 | equal branches; repeated or always-true test; value overwritten before a read |
| `Skier_Init__FP4Moby` | 540 | repeated or always-true test; value overwritten before a read |
| `SentryTurret02_ModifyJointsCallback__FP4Moby` | 540 | value overwritten before a read |
| `BlasterShot_EmitStreaks__FP4MobyP4VEC4` | 528 | repeated or always-true test |
| `MOBY_BlendMobyAnim__FP4MobyUifbT3f` | 524 | repeated or always-true test; value overwritten before a read |
| `FireProjectile__28LizardThug_ThrowHomingBeaconPC4VEC3` | 524 | value overwritten before a read |
| `ShardGunShot_Update__FP4Mobyf` | 520 | repeated or always-true test |
| `BoltThief_Destroy__FP4MobybT1` | 512 | equal branches; repeated or always-true test |
| `Chuunin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 492 | repeated or always-true test |
| `func_L01_05DCF0` | 484 | equal branches |
| `Update__23Doppleganger_Suspiciousf` | 480 | value never read |
| `__10ApeGeomDef` | 472 | value overwritten before a read |
| `func_L03_150040` | 472 | equal branches; repeated or always-true test |
| `GCSFRAG_CreateTroupe__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefiPC4VEC3ffT5` | 472 | empty loop; value never read |
| `MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui` | 464 | value overwritten before a read |
| `VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii_L08` | 436 | repeated or always-true test |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | value never read |
| `TIE_EnableCollision__FP3Tie` | 432 | repeated or always-true test; value overwritten before a read |
| `apePs2LoadIrx__FPCciT0` | 432 | repeated or always-true test |
| `BeginMaterial__Q217Shader_ScreenWarp20AglShader_ScreenWarpP11AglMaterial` | 428 | empty loop; value never read |
| `HUD_ConvertHudFont_To_UTF16__FPUcPUsUiUi` | 424 | repeated or always-true test |
| `OnFinishReadFile__14MemCardManageriPv` | 420 | equal branches |
| `func_L01_0A3D38` | 408 | equal branches |
| `Lvl07FallingWaves_Update__FP4Mobyf` | 404 | equal branches |
| `Ryno_RynoceratorVaporize__FP4Moby` | 388 | repeated or always-true test |
| `ArenaMolotovCocktail_SetTrigger__FP4Moby` | 388 | value overwritten before a read; value never read |
| `RATCHET_WeaponSelect__FP6PLAYER` | 388 | repeated or always-true test; value overwritten before a read |
| `RunFromPlayer__21CasinoTouristHysteric` | 388 | value never read |
| `EnemyEliteCar_Init__FP4Moby` | 380 | value overwritten before a read |
| `Walloper_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 380 | value overwritten before a read; value never read |
| `OnFinishGetDir__14MemCardManageriPv` | 376 | equal branches; repeated or always-true test |
| `CuffLinkBomb_Explode__FP4MobyPC4VEC3` | 372 | equal branches |
| `__19AglRenderTargetBaseP10AglTexture` | 372 | empty loop |
| `__19AglRenderTargetBase20AglRenderTargetEType` | 364 | empty loop |
| `GCSWORLD_Init__Fi` | 360 | repeated or always-true test |
| `Lvl08ThornsSpawner_GetLinearPosition__FP4MobyP4VEC3T1` | 348 | value overwritten before a read; value never read |
| `DEBUGDRAW_DrawTriangle__FPC4VEC3N20UiPC7MATRIX4` | 348 | value never read |
| `HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f` | 344 | repeated or always-true test |
| `GadgetBot_GetExtraContentSize__Fv` | 344 | empty loop; value never read |
| `DSAMP_WriteFile__FPCcP4VEC3Ui` | 340 | value never read |
| `Doppleganger_Term__FP4Moby` | 336 | repeated or always-true test |
| `ClankShip_Init__FP4Moby` | 336 | value overwritten before a read |
| `MOBY_InitializeAnimSet__FP4MobyP19GDE_AnimationHeader` | 328 | value never read |
| `RobotNinja_Term__FP4Moby` | 328 | repeated or always-true test |
| `EnemyJetSki_Push__FP4Mobyb_L17` | 328 | repeated or always-true test |
| `Lvl02GuyWire_InitType__FP8MobyType` | 324 | repeated or always-true test |
| `Open__10ApeZipFilePCcT1` | 316 | value overwritten before a read |
| `HUD_DrawScreenS__FUiffUif` | 312 | repeated or always-true test |
| `CLANK_PreventWalkoff__FP5CLANK` | 312 | equal branches; repeated or always-true test |
| `ShrapnelMoby_InitType__FP8MobyType` | 312 | repeated or always-true test |
| `WEAPON_GetGroupMask__FRUsUii` | 312 | repeated or always-true test |
| `Arena4Sudzer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 312 | value overwritten before a read |
| `DanceGuest_Init__FP4Moby` | 308 | repeated or always-true test |
| `ArenaAmoeboidSmall_Term__FP4Moby` | 308 | repeated or always-true test |
| `PostAnimCallback__15ArenaCartSiphonP4Moby` | 300 | repeated or always-true test |
| `func_L01_1B8240` | 296 | value stored again unchanged |
| `HUD_DrawScreen__FUiUif` | 292 | repeated or always-true test |
| `GLOBALVARS_SelectNextWeaponWithAmmo__FUii_L01` | 272 | undefined order of evaluation |
| `SetTargetPos__15AlertSuspicious` | 272 | value overwritten before a read |
| `IMSporeFakeMoby_Update__FP4Mobyf` | 272 | value never read |
| `GBEnergy_Update__FP4Mobyf` | 268 | equal branches; repeated or always-true test |
| `DroneSpawner_DrawSpawnEffect__FP4Moby` | 268 | value overwritten before a read |
| `Ascii2Sjis__14MemCardManagerUc` | 268 | value stored again unchanged |
| `_$_11AglTopology` | 264 | repeated or always-true test |
| `SCRNMAP_TransformMapToView__FffPsT2` | 252 | value overwritten before a read |
| `DrippyFire_RegisterParticleSystem__FUiUi` | 252 | value copied twice |
| `HoloDisguise_Destroy__FP4Moby_L01` | 232 | repeated or always-true test; value overwritten before a read |
| `SetRenderObj__17AglEmitPropertiesP10AglSubMesh` | 232 | equal branches; repeated or always-true test; value never read |
| `QueryVec3Attribute__C12TiXmlElementPCcP5AVec3RC5AVec3` | 232 | equal branches |
| `QueryVec2Attribute__C12TiXmlElementPCcP5AVec2RC5AVec2` | 228 | value overwritten before a read; value never read |
| `ZillaBotNinja_Attack__FP4Moby` | 224 | equal branches; value overwritten before a read |
| `RenderMesh__Q218Shader_GeoParticle21AglShader_GeoParticleR22AglSubMeshRenderParams` | 208 | value never read |
| `VEC3_WriteFile__FPCcP4VEC3Ui` | 204 | value overwritten before a read |
| `ExplosiveTank_DrawSplotch__FP4Moby` | 200 | value overwritten before a read; value never read |
| `Arena5Controller_UpdateEntryCam__Fv` | 184 | value never read |
| `MoneyClipLure_UpdateEffects__FP4Moby` | 180 | value never read |
| `func_L01_040FE0` | 180 | value overwritten before a read |
| `CanActivate__28HenchbotGondola_ChargeAttack` | 180 | value never read |
| `CanActivate__29HenchbotCarnival_ChargeAttack` | 180 | value never read |
| `Update__5Glidef` | 176 | value never read |
| `__19AglPostProcMaskBase` | 172 | value overwritten before a read |
| `Lvl04GondolaChaseCtrl_Init__FP4Moby` | 172 | value overwritten before a read |
| `Begin__12ChuuninReset` | 156 | equal branches; repeated or always-true test |
| `Render__15AglPrimMeshBaseRC4AMtxUc` | 152 | value overwritten before a read |
| `SCRNVENDOR_InitMoby__FUiUi` | 148 | repeated or always-true test |
| `BlendAnim__13ArenaBehaviorPC8AnimDatabT2f` | 140 | repeated or always-true test |
| `Update__13ArenaBehaviorf` | 136 | repeated or always-true test |
| `Skier_Moved__FP4Moby` | 124 | empty loop; value never read |
| `Snowmobile_Moved__FP4Moby` | 124 | empty loop; value never read |
| `ReadADC__18AglPs2BuildMeshInfUiUiRUi` | 120 | equal branches; repeated or always-true test |
| `DoVortex__15ArenaCartSiphon` | 116 | value overwritten before a read; value never read |
| `GBEnergy_Init__FP4Moby` | 116 | value overwritten before a read |
| `Render__10AglSubMeshRC4AMtx` | 112 | value overwritten before a read |
| `Update__12ChuuninResetf` | 108 | equal branches |
| `SetGridDim__25AglPostProcScreenWarpBaseUcUc` | 80 | value never read |
| `func_FE_0AD490` | 72 | empty loop |
| `aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState` | 72 | value never read |
| `GAMEMAP_IsMapLoaded__Fv` | 68 | repeated or always-true test |
| `crc32` | 44 | repeated or always-true test |
| `__register_frame_info` | 40 | libgcc text, origin to confirm |
| `__register_frame_info_table` | 40 | libgcc text, origin to confirm |
| `AllocRegion__6ApePVS` | 36 | post-increment through an int copy |

## Published sources with a similar form

These proved sources of the same lot also keep such an operation, because the
retail code performs it. The list holds the clear cases from the review notes
and is not complete. In addition, many sources store a base virtual table and
then the derived one, as inlined C++ constructors do. The maintainer accepted
the form on 2026-12-22, under the conditions given in `AGENTS.md`.

| Form | Sources |
| --- | --- |
| A value or result that is never read | `ClankSnowboard_Moved__FP4Moby`, `EnemyVan_Moved__FP4Moby`, `LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv`, `ANIM_ApplyManipulators__FP10ANIM_Mixerb`, `ExpatGuard_TypePreDrawBegin__FPC8MobyType`, `GCSMAXI_Init__Fv`, `sceScfGetLanguage`, `func_L02_00DB68` |
| A store or loop without effect | `DamIntro_Update__FP4Mobyf`, `VOTrigger_Update__FP4Mobyf`, `PlayAnimBlend__17ApeAnimCompositorUi…` (2 versions), `ArenaLizardThug_KickoffMoby__FP4MobyN20Pv`, `Reset__Q23IFF7CReader`, `WEAPON_Init__FP6PLAYER` |
| A redundant or repeated test | `Lvl02StartCam_Update__FP4Mobyf`, `Lvl04StartCam_Update__FP4Mobyf`, `GasTrapController_Update__FP4Mobyf`, `SCRNVENDOR_ProcessPurchase__Fv`, `EnemyCar_UpdateNormal__FP4MobyT0PC4VEC3i`, `EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i`, `func_L01_138130`, `BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe`, `BOLTCRANK_GetDirection__FP7RATCHET` |
| An empty branch | `PlasmaWhip_Update__FP4Mobyf` |
| Two branches or cases with the same body | `UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi_…` (12 versions), `OmniKeyController_Input__FP4Moby`, `SuckCannonCometShared_Update__FP4Mobyf`, `Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType` |
