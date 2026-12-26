# Matching level bodies held back

These 115 functions (154,256 bytes) have a C source that links exactly at every
placement, but the source is not in the repository: it needs a form that the
project does not accept, or not without the maintainer's agreement. The
functions whose redundant operation is visible in the retail code were added
after the decision below; what is left needs another form or another decision.

On 2026-12-22 the maintainer accepted a redundant operation that the retail
code itself performs (`AGENTS.md`, "Source methods of the sibling projects").
A function held back only for that reason can now be added, once its source is
reviewed against both conditions. A function held back for another reason, such
as the origin of a library text, still needs its own decision.

On 2026-12-24 the maintainer accepted, under the same two conditions, an empty
loop that the retail code itself performs. The functions listed below with only
that form can now be proposed, once each source is reviewed against both
conditions; they stay in the table until their source is added.

On 2026-12-25 the maintainer accepted, under the same two conditions, a read or
a copy of a value that the retail code itself leaves unset. The level and boot
functions listed below with only that form can now be proposed in the same way.

The third column names the form. It was sorted by keywords from the review
notes and is a guide, not a measurement; one function can have several forms.

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_L03_185C48` | 28,352 | dead counter or const assignment in a static initialiser |
| `func_L14_1855D8` | 27,936 | dead counter or const assignment in a static initialiser |
| `func_L01_12D340` | 2,604 | operation without a retail instruction |
| `__14DrawObjManager_L03` | 2,428 | empty loop that the retail code performs |
| `__14DrawObjManager_L09` | 2,412 | empty loop that the retail code performs |
| `__14DrawObjManager_L05` | 1,980 | empty loop that the retail code performs |
| `__14DrawObjManager_L24` | 1,980 | empty loop that the retail code performs |
| `__14DrawObjManager_L16` | 1,972 | empty loop that the retail code performs |
| `__14DrawObjManager_FE` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L01` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L20` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L29` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L31` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L11` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L17` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L30` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L02` | 1,948 | empty loop that the retail code performs |
| `__14DrawObjManager_L04` | 1,948 | empty loop that the retail code performs |
| `Arena4Controller_Update__FP4Mobyf` | 1,916 | branch with equal bodies that leaves no test in the retail code |
| `Evaluate__24ApeAnimMergeOperatorNodef` | 1,832 | counter cleared twice; the retail code copies the first cleared value |
| `GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv` | 1,780 | operation without a retail instruction |
| `ZillaBotWave_Update__FP4Mobyf` | 1,776 | repeated or always-true test |
| `EnemyEliteCar_PostAnimCallback__FP4Moby` | 1,572 | self-copy in a helper, without a retail instruction |
| `func_FE_0417E8` | 1,544 | counter cleared twice; the retail code copies the first cleared value |
| `ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType_L03` | 1,536 | self-copy in a helper, without a retail instruction |
| `Kingpin_DrawDistanceMeter__FPv` | 1,520 | callee declared against its definition |
| `HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5_L01` | 1,448 | reads the entry before a list, as in the retail code |
| `Evaluate__22ApeAnimAddOperatorNodef` | 1,440 | counter cleared twice; the retail code copies the first cleared value |
| `WEAPON_Update__FP6PLAYERf` | 1,428 | equal branches; repeated or always-true test |
| `SetRenderState__15AglRenderTarget` | 1,300 | empty loop that the retail code performs |
| `ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62` | 1,292 | operation without a retail instruction |
| `Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby` | 1,212 | pointer to a member that only orders two loads |
| `RENDEREFFECT_DoFilmNoise__Fv` | 1,200 | empty loop of the retail code, and an access past an array |
| `Update__20ChuuninStealthAppearf` | 1,144 | unset value read, as in the retail code |
| `WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby` | 1,092 | unused array element that only the stack frame shows |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | unused local that only the stack frame shows |
| `Update__20CasinoGuard_GetClankf` | 1,028 | self-copy in a helper, without a retail instruction |
| `BoltThiefBomb_Update__FP4Mobyf` | 1,024 | self-copy in a helper, without a retail instruction |
| `GBEmitter_Update__FP4Mobyf` | 1,008 | empty loop that the retail code performs |
| `ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0_L03` | 980 | read of an unset vector component, as in the retail code |
| `Evaluate__18ApePointMassSolverif` | 964 | empty loop that the retail code performs |
| `LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv` | 932 | empty loop that the retail code performs |
| `PiggyMeat_EatMeat__FP4MobyP6PLAYER` | 908 | operation without a retail instruction |
| `BOLTACTOR_ActorAnimate__FP12ACTOR_Troupe` | 896 | extra parameter without a trace in the retail code |
| `PostAnimCallback__9CardShootP4Moby` | 896 | unset value read, as in the retail code |
| `PostAnimCallback__9MobyFlameP4Moby` | 864 | unset value read, as in the retail code |
| `YetiBoulder_DrawCallback__FP4Moby` | 852 | unset value read, as in the retail code |
| `UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby` | 848 | unset value read, as in the retail code |
| `KlunkGadgetbot_Climb__FP4Moby` | 788 | one local for two values |
| `OperaMothra_GetShootPos__FP4MobyUi` | 784 | unset value read, as in the retail code |
| `AmoeboidSmall_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `Amoeboid_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `GetDesiredSubState__16StrafeController` | 768 | unset value read, as in the retail code |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | value never read |
| `HUDDIAG_Update__FUi` | 756 | empty loop that the retail code performs |
| `Update__16WaitressSurprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Update__17GemGuard_Surprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Update__20CasinoGuard_Surprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Arena3Dodgeball_Update__FP4Mobyf` | 720 | unset value read, as in the retail code |
| `Update__18CasinoGuard_GetHitf` | 692 | self-copy in a helper, without a retail instruction |
| `Update__21CasinoTouristSurprisef` | 692 | self-copy in a helper, without a retail instruction |
| `LASERBOLTBASE_ReflectInSphere__FPC4VEC3f` | 688 | self-copy in a helper, without a retail instruction |
| `func_L01_016A08` | 688 | unset pointer copied, as in the retail code |
| `Begin__11EnemyPatrol` | 684 | self-copy in a helper, without a retail instruction |
| `EnemyEliteCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1` | 680 | unset value read, as in the retail code |
| `EnemyCar_AdjustDirToHitTarget__FP4MobyP4VEC3T1` | 672 | unset value read, as in the retail code |
| `EnemyCycle_AdjustDirToHitTarget__FP4MobyP4VEC3T1` | 672 | unset value read, as in the retail code |
| `EnemySpeedBoat_AdjustDirToHitTarget__FP4MobyP4VEC3T1` | 672 | unset value read, as in the retail code |
| `MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby` | 648 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby` | 644 | C++; unused empty object that only the stack frame shows |
| `TieSlider_Update__FP4Mobyf` | 632 | value always replaced before use |
| `Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1` | 584 | extra parameter without a trace in the retail code |
| `DRAW_FormGridQuarterUV__FP16DRAW_VertexUVPosiii` | 540 | conversion of a negative float to unsigned, undefined in C, as in the retail code |
| `Begin__23SensorDogState_JumpDown` | 492 | unset value read, as in the retail code |
| `MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory` | 492 | C++; unused empty object that only the stack frame shows |
| `NefariousBomb_Launching__FP4Moby` | 492 | unset value read, as in the retail code |
| `MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 488 | C++; unused empty object that only the stack frame shows |
| `readTexPSMT8__FiiiiiiPvT6` | 448 | credit to a public source not yet verified |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | value never read |
| `PostAnim__17GCSHIP_DeathState` | 432 | extra parameter without a trace in the retail code |
| `BeginMaterial__Q217Shader_ScreenWarp20AglShader_ScreenWarpP11AglMaterial` | 428 | empty loop that the retail code performs |
| `MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory` | 424 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory` | 384 | C++; unused empty object that only the stack frame shows |
| `__19AglRenderTargetBaseP10AglTexture` | 372 | empty loop that the retail code performs |
| `GetStr__Fi_L01` | 368 | reads past the end of a table, as in the retail code |
| `__19AglRenderTargetBase20AglRenderTargetEType` | 364 | empty loop that the retail code performs |
| `func_L01_1B8240` | 296 | operation without a retail instruction |
| `GetAnimationLibrary__19ApeAnimationLibraryUi` | 292 | unset value read, as in the retail code |
| `__8AglLight` | 284 | empty loop that the retail code performs |
| `Spawn__16ContagiousChargeP4MobyPC22ContagiousChargeConfigUiT1` | 280 | unset value read, as in the retail code |
| `GLOBALVARS_SelectNextWeaponWithAmmo__FUii_L01` | 272 | two writes without a sequence point |
| `JackChaseBomb_Explode__FP4Moby` | 256 | address of a local taken without a trace in the retail code |
| `adler32_combine` | 244 | library text without its notice |
| `HUDHEALTHBAR_Render__Fv` | 236 | empty loop that the retail code performs |
| `SecurityLaserRotating_Goop__FP4Moby_L01` | 224 | callee declared void against its definition |
| `CreateIconFile__14MemCardManagerPCcN21` | 216 | callee declared against its definition |
| `PostAnimCallback__10GBM_AttackP4Moby` | 216 | extra parameter without a trace in the retail code |
| `OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData` | 204 | two branches with one body that the retail code holds once |
| `Spore_InitType__FP8MobyType` | 196 | callee declared void against its definition |
| `_sceCdSC` | 176 | `volatile` on memory whose other writer is not shown |
| `PLAYER_GetBaseMeleeDamage__FP6PLAYER` | 164 | two cases with one body that the retail code holds once |
| `GetDesiredState__14GadgetBotSwing` | 156 | two branches with one body that the retail code holds once |
| `GetBoneMtxArray__11ApeSkeleton` | 128 | empty loop that the retail code performs |
| `Skier_Moved__FP4Moby` | 124 | empty loop that the retail code performs |
| `Snowmobile_Moved__FP4Moby` | 124 | empty loop that the retail code performs |
| `Begin__10NoWalkFall` | 104 | self-copy in a helper, without a retail instruction |
| `aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState` | 72 | unused local that only the stack frame shows |
| `func_FE_0AD490` | 72 | empty loop that the retail code performs |
| `HUD_UpdateForcedModeCounter__Fv` | 68 | two writes without a sequence point |
| `_$_17AglPtlConstrainer` | 48 | operation without a retail instruction |
| `GetCollisionInstance__10ApePhysicsUi` | 40 | empty endless loop in the retail code, written as a self call |
| `__register_frame_info` | 40 | libgcc text, origin to confirm |
| `__register_frame_info_table` | 40 | libgcc text, origin to confirm |
| `LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb_L01` | 28 | helper without evidence in the retail code |
| `OperaShared_Init__Fv` | 28 | `volatile` on memory whose other writer is not shown |

These 17 boot functions (12,968 bytes) are held back as well:

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_00187C50` | 2,524 | newlib text (`qsort.c`), notice to confirm |
| `func_00153B38` | 2,236 | two branches with one body that the retail code holds once |
| `func_00166290` | 1,568 | two cases with one body that the retail code holds once |
| `func_00163250` | 1,508 | two cases with one body that the retail code holds once |
| `func_00149590` | 1,164 | matches only with the compiler of `boot-frame-up` and the assembler of `rac5-pinned-mfc1`, a pair without a profile |
| `func_00183228` | 764 | empty loop that the retail code performs |
| `func_00166CF8` | 708 | two cases with one body that the retail code holds once |
| `func_0011CBC8` | 636 | unset value read when a part of the picture is empty, as in the retail code |
| `func_0018DDD0` | 464 | newlib text (`locale.c`), notice to confirm |
| `func_0016C028` | 328 | unset value read, as in the retail code |
| `func_00194078` | 328 | `volatile` on a local copy that nothing else writes; the retail code reads the number twice from it |
| `func_00113B68` | 192 | unset value read, as in the retail code |
| `func_00148860` | 168 | base table store without a retail instruction |
| `func_00174C28` | 124 | base table store without a retail instruction |
| `func_00162BF8` | 116 | always-false test without a retail instruction |
| `func_00162C70` | 88 | always-false test without a retail instruction |
| `func_0015E1A0` | 52 | list walk without another effect, as in the retail code |

## Published sources with a similar form

These proved sources of the same lot also keep such an operation, because the
retail code performs it. The list holds the clear cases from the review notes
and is not complete. In addition, many sources store a base virtual table and
then the derived one, as inlined C++ constructors do. The maintainer accepted
the form on 2026-12-22, under the conditions given in `AGENTS.md`.

Many vector sources build a result in a temporary on the stack that nothing
reads again, or copy the fourth component of a vector without setting it. The
retail code has these stores and copies; they come from the operators of the
engine's vector classes, which return their result by value.

| Form | Sources |
| --- | --- |
| A value or result that is never read | `ClankSnowboard_Moved__FP4Moby`, `EnemyVan_Moved__FP4Moby`, `LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv`, `ANIM_ApplyManipulators__FP10ANIM_Mixerb`, `ExpatGuard_TypePreDrawBegin__FPC8MobyType`, `GCSMAXI_Init__Fv`, `sceScfGetLanguage`, `func_L02_00DB68` |
| A store or loop without effect | `DamIntro_Update__FP4Mobyf`, `VOTrigger_Update__FP4Mobyf`, `PlayAnimBlend__17ApeAnimCompositorUi…` (2 versions), `ArenaLizardThug_KickoffMoby__FP4MobyN20Pv`, `Reset__Q23IFF7CReader`, `WEAPON_Init__FP6PLAYER` |
| A redundant or repeated test | `Lvl02StartCam_Update__FP4Mobyf`, `Lvl04StartCam_Update__FP4Mobyf`, `GasTrapController_Update__FP4Mobyf`, `SCRNVENDOR_ProcessPurchase__Fv`, `EnemyCar_UpdateNormal__FP4MobyT0PC4VEC3i`, `EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i`, `func_L01_138130`, `BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe`, `BOLTCRANK_GetDirection__FP7RATCHET` |
| An empty branch | `PlasmaWhip_Update__FP4Mobyf` |
| Two branches or cases with the same body | `UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi_…` (12 versions), `OmniKeyController_Input__FP4Moby`, `SuckCannonCometShared_Update__FP4Mobyf`, `Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType` |
