# Forms that the retail code shows only through a trace

A matching source sometimes needs a declaration or an operation that leaves no
instruction of its own in the retail code. The maintainer accepted such forms on
2026-12-26 (`AGENTS.md`, "Source methods of the sibling projects"), under
conditions, and this page lists every function that uses one. The source states
the form.

What this page does not claim: that the original source had exactly this text.
The retail code proves the trace, not the words. The third table is the
weakest: another text could leave the same trace.

"Without it" is the best result of the source without the form, with the
compiler of the function: instruction words that agree in their place, of all
words of the function. "Forms" is the number of other forms that were compiled
without a match; the large numbers come from generated variants.

## Variables and objects that only the stack frame shows

The frame of the retail function holds room that no instruction uses, and
nothing else explains it.

| Function | Bytes | Form | Trace | Without it |
| --- | ---: | --- | --- | ---: |
| `func_0018A3C0` | 4,164 | the 7-byte buffer for the text of an exponent of the public source, declared and not used | 16 bytes of the frame that no instruction uses | 914/1041 |
| `KudzuEye_ModifyJointsCallback__FP4Moby` | 3,820 | an array of three vectors whose middle one nothing uses | 16 bytes between two vectors of the frame that no instruction uses | 765/955 |
| `SCRNINVENTORY_RenderMoby__Fv_L01` | 2,912 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 664/728 |
| `SCRNINVENTORY_RenderMoby__Fv_L03` | 2,912 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 664/728 |
| `SCRNINVENTORY_RenderMoby__Fv_L05` | 2,912 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 664/728 |
| `SCRNINVENTORY_RenderMoby__Fv_L24` | 2,912 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 664/728 |
| `SCRNINVENTORY_RenderMoby__Fv_L29` | 2,912 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 664/728 |
| `SCRNINVENTORY_RenderMoby__Fv_L02` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `SCRNINVENTORY_RenderMoby__Fv_L04` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `SCRNINVENTORY_RenderMoby__Fv_L09` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `SCRNINVENTORY_RenderMoby__Fv_L11` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `SCRNINVENTORY_RenderMoby__Fv_L17` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `SCRNINVENTORY_RenderMoby__Fv_L30` | 2,904 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 662/726 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L01` | 2,608 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 601/652 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L03` | 2,608 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 601/652 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L05` | 2,608 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 601/652 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L24` | 2,608 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 601/652 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L29` | 2,608 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 601/652 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L02` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L04` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L09` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L11` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L17` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L30` | 2,604 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 600/651 |
| `PLAYER_AutoAim__FP6PLAYERiPP4MobyP4VEC3PC7MATRIX4PC4VEC3fbPC20PLAYER_AutoAimConfig` | 2,424 | three vectors in the loop and two in the last block that nothing uses | five places of the size of a vector in the frame that no instruction uses | 501/606 |
| `WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams` | 1,648 | the list of test points has room for four, of which two are used | the frame holds the room of the larger list | 351/412 |
| `Level06Box_Update__FP4Mobyf` | 1,616 | three vectors that nothing uses | 48 bytes at the end of the frame that no instruction uses | 388/404 |
| `GCP_CollideBody__FP16GiantClankPlayer` | 1,580 | a vector that nothing uses between the contact point and the push | a hole of 16 bytes in the frame | 314/395 |
| `FireLine_Update__FP4Mobyf` | 1,496 | a vector that nothing uses | the frame has room for one more vector between two others that no instruction uses | 335/374 |
| `HOOKSHOT_FindNearPlayer__FP7RATCHETb` | 1,264 | the search of the grid is a member of an object without data with an empty destructor | one slot of the frame that no instruction uses | 268/316 |
| `Render3D__10McpLoading` | 1,136 | a matrix for the third axis that nothing fills | the room in the frame | 229/284 |
| `WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby` | 1,092 | a position between the second and the third that nothing uses | the room in the frame | 248/273 |
| `MOBYCOL_IntersectSweptSphereWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3T3ffiiT1iiUib` | 1,064 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the upper corner of the box that no instruction uses | 246/266 |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds 16 bytes between the vector of the push and the surface that no instruction uses | 212/259 |
| `func_00102F60` | 948 | a matrix that nothing uses | 64 bytes of the frame that no instruction uses | 200/237 |
| `Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig` | 944 | two vectors in the loop that nothing uses | the room in the frame | 206/236 |
| `FindTarget__15StealthTakeDown` | 940 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds 16 bytes behind the two box corners that no instruction uses | 204/235 |
| `func_L01_00F658` | 856 | one vector that nothing uses | the room in the frame | 194/214 |
| `MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi` | 840 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 169/210 |
| `MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii` | 824 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes that no instruction uses | 196/206 |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 141/192 |
| `MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby` | 764 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 176/191 |
| `MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi` | 760 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes between the low point of the ray and its length that no instruction uses | 169/190 |
| `MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby` | 648 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 139/162 |
| `MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby` | 644 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes between the low point of the ray and its length that no instruction uses | 142/161 |
| `MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory` | 620 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the four box corners that no instruction uses | 125/155 |
| `func_L17_0E5F40` | 608 | a vector in the loop that nothing uses | the room in the frame | 113/152 |
| `MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii` | 552 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 102/138 |
| `MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory` | 492 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 118/123 |
| `MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 488 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 118/122 |
| `Sync__11ApeSkeleton` | 480 | a matrix in the loop that nothing uses | the frame has 64 free bytes between the scaled position and the temporary of the product | 101/120 |
| `MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi` | 468 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 115/117 |
| `MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 448 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the low point of the ray that no instruction uses | 106/112 |
| `MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory` | 424 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 102/106 |
| `DeflectParticles__21AglSimplePtlContainer` | 404 | a second vector is declared behind the position of the particle and never used | the frame holds room for a second vector behind the position that no instruction uses | 71/101 |
| `MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory` | 384 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds 16 bytes that no instruction uses, and nothing else but the saved registers | 72/96 |
| `MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii` | 372 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 90/93 |
| `SyncShaderMtx__11ApeSkeletonP4AMtx` | 336 | an object without data and with an empty destructor | 16 bytes of the frame that no instruction uses | 59/84 |
| `CalculatePolyNormal__21AglStencilShadowsBaseUsPUsP15AglShadowInVec3RC5AVec3P19AglShadowVolumeMesh` | 296 | a vector is declared between the two edges of the triangle and never used | the frame holds room for one more vector between the two edges that no instruction uses | 52/74 |
| `Serialize__Q212Shader_Decal22AglShaderProfile_DecalP11AglMaterialRQ33IFF8Material6Header` | 76 | an object of the log class, without data | 16 bytes of the frame that no instruction uses | 15/19 |
| `Serialize__Q214Shader_EnvMapS24AglShaderProfile_EnvMapSP11AglMaterialRQ33IFF8Material6Header` | 76 | an object of the log class, without data | 16 bytes of the frame that no instruction uses | 15/19 |
| `Serialize__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarpP11AglMaterialRQ33IFF8Material6Header` | 76 | an object of the log class, without data | 16 bytes of the frame that no instruction uses | 15/19 |
| `aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState` | 72 | an array of two register values | 16 bytes of the frame that no instruction uses | 14/18 |
| `Render__21AglSimplePtlContainerRC4AMtxP8AglLightUi` | 16 | local data of 416 bytes that nothing uses, written as one array | the size of the frame | 2/4 |

## Two cases or branches with one body

The compiler joined the two bodies, so the retail code holds them once. A trace
of both is left.

| Function | Bytes | Form | Trace | Without it |
| --- | ---: | --- | --- | ---: |
| `func_001551A8` | 10,260 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 2554/2565 |
| `Wrench_PostAnimCallback__FP4Moby` | 3,516 | the hit test of the first swing and the one of the other two swings are written apart with the same call | the retail tests for each of them before it goes to the one call; the choice of two saved registers counts two calls | 806/879 |
| `Update__9GBP_Wheelf` | 3,512 | both sides of the test of the start direction do the same | the test is still made and nothing uses its answer; the load of the timer stands behind it | 876/878 |
| `SCRNINVENTORY_Update__Fv` | 1,960 | the same two statements for both item modes behind the button that opens the quick select mode | the mode is read and the number 1 is loaded, and nothing uses either | 486/490 |
| `Arena4Controller_Update__FP4Mobyf` | 1,916 | both sides of the test of the spawn count the enemy | the answer of the spawn is kept in a saved register and nothing reads it | 421/479 |
| `func_00166290` | 1,568 | two sample formats have a case of their own with the same statements | the number 1 stands in a saved register in both halves | 356/392 |
| `func_00163250` | 1,508 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; two conversions to bytes stay apart | 124/377 |
| `GadgetBot_SmoothClampToFloor__FP4MobyPfT1` | 1,288 | two branches that set the mark and two that clear it | the choice of two saved registers counts the uses of two bodies of each kind | 305/322 |
| `EnemyCar_UpdateFire__FP4Moby20VehicleFormationFire` | 1,080 | the second kind of shot has a case with the same body as the default case | the number 2 is loaded and not used | 266/270 |
| `EnemySpeedBoat_UpdateFire__FP4Moby20VehicleFormationFire` | 1,080 | the second kind of fire and every later one have the same body | the number 2 is loaded and nothing reads it | 266/270 |
| `FindTarget__15StealthTakeDown` | 940 | collision shape 4 has the same body as all other shapes | the number 4 is loaded and nothing is compared with it | 228/235 |
| `func_00151518` | 916 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 212/229 |
| `func_00143620` | 880 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 210/220 |
| `MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi` | 840 | the tests of the two lists of primitives are two branches with the same body | the two lists are tested one after the other before one shared call, and the choice of the registers counts the uses of two bodies | 193/210 |
| `func_001620A8` | 836 | two sample formats have a case of their own with the same statements | the place for the result comes before the loop counter in the order of the registers | 179/209 |
| `func_001518B0` | 824 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 196/206 |
| `MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby` | 764 | the tests of the two lists of primitives are two branches with the same body | the two lists are tested one after the other before one shared call, and the choice of the registers counts the uses of two bodies | 120/191 |
| `JobStartCreateSaveSlotWait__14MemCardManageriPPvT2` | 748 | the texture is loaded in two places with the same statements | one more saved register | 174/187 |
| `func_00166CF8` | 708 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the number 1 stays in a register over a call | 89/177 |
| `ChangeSubstate__26ExpatGuardState_LeftBehindUi` | 528 | both branches store the same time | the flag is loaded and nothing reads it | 128/132 |
| `func_00171F20` | 512 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 105/128 |
| `func_00150D10` | 480 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 100/120 |
| `func_00152170` | 300 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 57/75 |
| `OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData` | 204 | the test of the type of the parent has two branches with one body | the name of the type is read and the value to compare with is built, but nothing is compared | 45/51 |
| `PLAYER_GetBaseMeleeDamage__FP6PLAYER` | 164 | two cases that return the same damage | the numbers 2 and 3 are tested one after the other, where cases with a common body are tested as a range | 39/41 |
| `GetDesiredState__14GadgetBotSwing` | 156 | two tests with the same body: ask for the default state | the first test jumps into the body of the second one; one joined condition builds a truth value first | 30/39 |
| `SCRNMAINMENU_SetMenuDataHackery__Fv` | 144 | the characters 1 and 0 have two branches with the same statements | the shared body stands between the two tests, and the second test jumps back to it | 32/36 |
| `func_00162BF8` | 116 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 28/29 |
| `LEVEL_GetHeroSkinToLoad__Fv` | 108 | for one group of levels the number of the level is tested again, and both ways choose the same skin | a copy of the upper half of the address of the level number is left for the second read, and nothing uses it | 26/27 |
| `func_00162C70` | 88 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 21/22 |
| `LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb_L01` | 28 | both answers of the test of the file state return the same handle | the test stays a branch with two returns | 2/7 |

## Operations without effect that the compiler removed

The last resort: a test, a copy or a calculation whose result nothing uses. It
leaves an indirect trace, such as a saved register that nothing reads or the
order of two instructions.

| Function | Bytes | Form | Trace | Without it | Forms |
| --- | ---: | --- | --- | ---: | ---: |
| `func_00120250` | 6,116 | the loop of doubled pixels draws nothing where one of the two rows is missing | the source and the second row are in $a2 and $a3, in front of the first row in $t0 | 1511/1529 | 97 |
| `Walloper_PostAnimCB__FP4Moby` | 4,284 | the helper that emits dust between two places works out whether they differ, and nothing reads the answer | the order of the thirteen stack slots that hold shared addresses | 1029/1071 | 350 |
| `Wrench_PostAnimCallback__FP4Moby` | 3,516 | the helper that normalizes a vector copies a short one to its output, here onto itself | the registers around the length test | 869/879 | 13 |
| `Update__9GBP_Wheelf` | 3,512 | two range tests round the blend of the direction, whose answers nothing reads | the registers of the values in front of and behind the blend | 871/878 | 33 |
| `ThermOpticGlasses_ScreenColorDetails__FP4Moby` | 3,504 | three small helpers take their numbers by reference, so each is copied to memory and read back | the order of the saved values on the stack | 756/876 | 25 |
| `PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f` | 3,012 | an angle that nothing reads gets its sign, and in the other branch a second angle is stored and never read | the angle is measured and thrown away; the register of the dot product counts one more use; a zero is loaded again | 729/753 | 11 |
| `FlyingCar_ActorRender__FP12ACTOR_Troupe` | 2,608 | a test for a car that has faded out and is done, and nothing reads what it sets | the choice of the registers behind it | 646/652 | 517 |
| `func_L01_00FE50` | 2,544 | a test behind the query whether the smoothing can be cleared at once, whose answer nothing reads | the address of the axes of the camera is made again in the branch of a hit although a register holds it | 633/636 | 1900 |
| `Lvl07GearEventCtrl_Update__FP4Mobyf` | 2,292 | the phase of the bomb is converted to a byte for the comparison | the phase has a register of its own, set behind the one that holds the same number 1 for the listener and the mode | 564/573 | 900 |
| `func_L01_010840` | 2,268 | the pointer to the up axis starts as null and is always replaced | the choice of the registers behind it | 546/567 | 10 |
| `Arena2Controller_Update__FP4Mobyf` | 2,180 | the number of tubes to open is set to zero after its last read | the number of tubes and the hazards of the wave have each other's saved register | 535/545 | 95 |
| `Kingpin_Init__FP4Moby` | 2,060 | when the loop over the guards ends, the last guard is taken once more, which nothing reads | the constants stay inside the loop, and the order of the stack slots | 406/515 | 1787 |
| `GCS_FIRESMOKETRAIL_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext` | 2,052 | a range check of the glow, the smoke and the life of a particle between its two cards, whose answer nothing reads | the choice of the float registers round the two cards | 498/513 | 10000 |
| `func_L01_16A648` | 1,924 | a test whose result is not read asks whether the ribbon ends in a point | a coordinate is loaded back from the stack although a register still holds it | 474/481 | 6150 |
| `RenderMenuLayer__Fv` | 1,852 | behind the menus the length of the first list is read once more and, when it is not zero, the mission of the selected line is taken as the one to show at the bottom; the current mission replaces it before it is read | a saved register is stored and restored without any use, and the address of that length sits in another register at the start | 456/463 | 40 |
| `Evaluate__24ApeAnimMergeOperatorNodef` | 1,832 | the counter of the loop over the channels of a child is cleared twice | the counter is loaded from the place of the slot number, which was cleared just before, instead of being cleared | 437/458 | 14 |
| `PostAnimCallback__13LightningTreeP4Moby` | 1,816 | the camera is asked for at the start and the answer is not read | the end of the first block | 380/454 | 420 |
| `GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv` | 1,780 | two factors are one: the third one of the mesh and the distance of the fan | the choice of the registers behind them | 375/445 | 13 |
| `GCSASTEROID_ActorRender__FP12ACTOR_Troupe` | 1,756 | the note that a matrix has a scale is cleared again at the end, where nothing reads it | two saved registers | 424/439 | 856 |
| `COL_FindFirstIntersectingTriOrthog__FUcUcUcR4VEC3fPfPbf` | 1,748 | a range test of the distance at the end of a step, whose answer nothing reads | the order of two saved float registers | 428/437 | 750 |
| `VehicleMissile_Update__FP4Mobyf` | 1,696 | the helper that turns the missile compares two floats, and its caller does not use the result | a register is copied after the first call of a block and not at its end, which a comparison of floats behind the last call explains | 422/424 | 10 |
| `func_L01_017440` | 1,684 | a range check of the speed behind the last move, with an empty body | the high half of the address of the speed is kept in a saved register behind its last use | 405/421 | 258 |
| `PlasmaWhip_LineUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext` | 1,672 | a test that the player is alive in front of the check of the room, whose answer nothing reads | the comparison of the room stands behind the block in front of it and leaves a register free | 415/418 | 1700 |
| `WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams` | 1,648 | behind the spin step, a check whether the spin has left the range from 0 to 1 has a result that nothing reads | the step of the phase starts behind the store of the spin, where the two would otherwise be mixed | 399/412 | 20 |
| `EnemyEliteCar_PostAnimCallback__FP4Moby` | 1,572 | the helper that points a transform along a direction gets the direction of the transform itself and copies it onto itself | the address of the direction is kept in a saved register over the call before the copy | 386/393 | 9 |
| `func_00166290` | 1,568 | six checks with an empty body, of the lengths, the speakers and the loop | the arrangement of the speakers and the mode flags are in higher registers although lower ones are free | 363/392 | 65000 |
| `func_FE_0417E8` | 1,544 | a loop counter is set to zero where it is declared and again in the loop | the choice of two registers | 383/386 | 8 |
| `FlamethrowerPen_DoCollision__FP4Moby` | 1,500 | the helper that normalizes a vector copies a short one to its output, here onto itself | the three parts of the vector stay in their registers beside the squares | 356/375 | 10 |
| `GCS_StartWaveLetter__FPC14GCS_WaveConfigi` | 1,500 | a check whether the letters fit, inside the last loop, whose answer nothing reads | the loop counter has a register of its own although the loop has no other body | 370/375 | 4000 |
| `Update__8CPChargef` | 1,456 | the last phase of the charge has a branch without statements | the address of the position is taken on the way from this branch to the puffs of smoke | 356/364 | 44 |
| `Evaluate__22ApeAnimAddOperatorNodef` | 1,440 | a loop counter is set to zero where it is declared and again in the loop | the choice of the registers | 336/360 | 8 |
| `Update__28HenchbotGondola_ChargeAttackf` | 1,400 | after the explosion the flag that says whether a gondola was touched is worked out once more and never read | the flag and another value have their two saved registers the other way round than they would if the flag's last use were the test in front of the explosion | 343/350 | 30 |
| `AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby` | 1,384 | the second half of a range test of the offset, whose answer nothing reads | the first half stands in the retail code without any effect, and the copy of the position just before it uses three float registers | 340/346 | 250 |
| `agxDrawPrimitive__F11AgxPrimTypeUiUi` | 1,364 | a test behind the lock of the vertex buffer clears the pointer to the buffer, which is loaded again before its next use | the size of a vertex is loaded only behind the store of the lock | 336/341 | 4400 |
| `RenderHiLite__15ApeGeomInstanceR23AglTopologyRenderParamsQ215ApeGeomInstance13ApeHiLiteTypeRC7ApeRGBARC5AVec3` | 1,348 | a check that the material exists, which nothing reads, and the mesh counter put back to zero behind the loop | the addresses of the material's name and of the second material are copied to a second register early; the constants and the address of the render buffer are made again for every mesh | 305/337 | 34 |
| `func_0014EBA0` | 1,348 | a division of the length whose result nothing reads | the store of the first quotient stays in front of the branch behind it | 336/337 | 17 |
| `ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62` | 1,292 | a fade is worked out from the scroll offset and nothing reads it | the offset is compared with zero and nothing reads the result | 205/323 | 11 |
| `HUD_RenderHealthNormal__FP22HUD_MainHudElementData` | 1,276 | a range check of the experience with an empty body | 0 and 1 are kept in saved float registers, and the order of the loads behind the width call | 299/319 | 190 |
| `HOOKSHOT_FindNearPlayer__FP7RATCHETb` | 1,264 | the helper that normalizes a vector copies a short one to its output, here onto itself | the parts of the direction stay in their registers beside the squares | 304/316 | 10 |
| `func_00128DA8` | 1,240 | five checks of the figures with an empty body | four values are each in $a1, one of them copied there first | 272/310 | 6000 |
| `WeaponPickup_UpdateShowDelivery__FP4Moby` | 1,232 | the helper that turns a model gets the up axis of the model itself and copies it onto itself | the order of the arguments of the call | 307/308 | 23 |
| `BackgroundPerson_Init__FPC8MobyTypePC22BackgroundPersonConfigPC27BackgroundPersonDamageParamUi` | 1,220 | two checks whose results nothing reads | the numbers that stay inside the loop over the models | 286/305 | 13 |
| `SUBTITLE_FindSubtitle__FiiUiPbT3` | 1,172 | the variable for the line is cleared where it is declared, and set before its first use | the copy of the line is read behind it and not the parameter | 279/293 | 12 |
| `Render3D__10McpLoading` | 1,136 | a check whose result nothing reads | the addresses that stay inside the loop over the faces | 242/284 | 11 |
| `JackCard_UpdateFly__FP4Moby` | 1,116 | two tests of the direction of the card, whose answers nothing reads | the constant of the period in front of the address of the frame counter, and the moby of the hit in two registers | 245/279 | 480 |
| `MCP_FontPrintWindowArea__FP20tFontPrintWindowData` | 1,088 | a limit on the middle of the window | a value is stored on the stack and never loaded | 261/272 | 10 |
| `MoneyClipLure_Checking__FP4Moby` | 1,084 | the helper that normalizes a vector copies a short one to its output, here onto itself | two parts of the difference stay in their registers beside the squares | 254/271 | 17 |
| `CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff_L03` | 1,072 | the fourth component of the position is set to one twice | the one store stands in front of the three other components; those of two axes are set twice in the retail code | 263/268 | 11 |
| `Skier_Splat__FP4MobyPC15CollSurfaceInfoPC4VEC3` | 1,060 | the helper that turns the skier stores the up vector that it was given, which is the skier's own one | the up vector is kept in a saved register over the call and nothing uses it behind it | 192/265 | 37 |
| `Update__22SensorDogState_Correctf` | 1,056 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of the registers; the first call of the helper has a visible copy | 249/264 | 9 |
| `GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3` | 1,032 | the position is copied onto itself when the way is blocked | two float registers are swapped on that path and not on the other one | 254/258 | 1500 |
| `Update__20CasinoGuard_GetClankf` | 1,028 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 249/257 | 13 |
| `BoltThiefBomb_Update__FP4Mobyf` | 1,024 | the direction of a bomb that does not move is copied onto itself by the helper that normalizes a vector | the differences of the coordinates stay in registers of their own up to the test | 240/256 | 13 |
| `CreateSphere__14AglSubMeshUtilP11AglMaterialii` | 984 | the angle is limited to the edge it has just reached, which is the same sum; the angle of the upper edge gets a start value that is overwritten before it is read | the angle is copied in front of its addition, and the number of the ring has the register of that copy | 240/246 | 4800 |
| `Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 960 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 239/240 | 14 |
| `DancePlantEvent_Update__FP4Mobyf` | 956 | the player is read into a variable that nothing uses | half of the address of the player stays in a saved register | 232/239 | 11 |
| `func_00102F60` | 948 | two checks with an empty body, before the loop over the strips and at its start | the loop loads three addresses again for every strip | 200/237 | 5400 |
| `func_L03_12D7C8` | 916 | a test whether only one wave is left, whose answer nothing reads | the radius is loaded into one register and copied at once into a second | 201/229 | 110 |
| `PiggyMeat_EatMeat__FP4MobyP6PLAYER` | 908 | the velocity is multiplied by 1 | the address of the velocity is kept in a saved register over the call that takes it | 189/227 | 11 |
| `TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby_L03` | 908 | the fourth component of the position is set to one twice | the one store stands in front of the three other components; those of two axes are set twice in the retail code | 222/227 | 11 |
| `ExpatGuard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 884 | a test that the guard is alive in front of the knockback, whose answer nothing reads | the order of two saved registers | 201/221 | 700 |
| `func_00176C30` | 884 | two divisions stored in variables that nothing reads | the choice of the registers behind them | 208/221 | 13000 |
| `sceGsSetDefDispEnv` | 884 | two divisions stored in variables that nothing reads | the choice of the registers behind them | 208/221 | 13000 |
| `UpdateWorldData__21ApePointMassBoneJoint` | 864 | the direction is assigned to itself after it is made one unit long | the register of an address; two other vector functions of this source are used in the same way with a visible copy | 214/216 | 10 |
| `FireProjectile__17ArenaAmoeboid_BudPC4VEC3` | 848 | the direction is turned in place, and the turn copies its height onto itself | the height is read before the position although it is needed only later | 199/212 | 1300 |
| `func_001620A8` | 836 | a loop counter is set to zero where it is declared and again in the loop | the counter is copied from the number of the part, which is zero, and the choice of two saved registers | 193/209 | 20 |
| `DRAW_FormSlicedCylinder__FP16DRAW_VertexUVPosiii` | 808 | two checks of the texture coordinate, one after every column and one after every slice, which nothing reads | the saved registers of the coordinates and of the counters | 163/202 | 32 |
| `Lvl04GondolaChaseCtrl_TypePostReset__FP8MobyType` | 748 | a test whether the chase has a state and its old mode lies before the new one, whose result is not read | the constant 2 is loaded again before the store of the mode | 178/187 | 107 |
| `Update__16WaitressSurprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `Update__17GemGuard_Surprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `Update__20CasinoGuard_Surprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `ThrowTie_GetBounceTarget__FP4Moby` | 720 | the squared distance of a target is checked against the start value of the hit distance | that start value is stored before the squared distance is loaded for the square root | 178/180 | 1713 |
| `Update__21SensorDogState_GetHitf` | 720 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 158/180 | 9 |
| `ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4_L03` | 708 | the cosine starts as 1 and is multiplied by its size | the cosine is moved into the register that held the 1 | 162/177 | 17 |
| `FountainPenInk_Spawn__FP4MobyPC4VEC3_L01` | 704 | a check that the step between two blobs lies between 0 and 1, which nothing reads | the choice of the registers | 162/176 | 25 |
| `Update__18CasinoGuard_GetHitf` | 692 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 150/173 | 9 |
| `Update__21CasinoTouristSurprisef` | 692 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 150/173 | 9 |
| `LASERBOLTBASE_ReflectInSphere__FPC4VEC3f` | 688 | a direction that is too short is copied onto itself by the helper that normalizes a vector | the registers and the order of the instructions round the test | 144/172 | 10 |
| `Level06Computer_Update__FP4Mobyf` | 684 | a second pointer to the list of bombs | the list is walked in one register and the address of the found bomb is worked out again from the start and the index | 161/171 | 27 |
| `Lvl01Timing02_Init__FP4Moby` | 644 | a check in front of the loop for a missing curve, whose answer nothing reads | all constants and index products stay inside the loop, although its counter starts at zero | 151/161 | 45 |
| `GCSLETTER_FleeStateUpdate__FPv` | 640 | the forward vector of the frame is copied onto itself by the helper that completes a frame | the choice of the registers | 143/160 | 9 |
| `func_0011CBC8` | 636 | four checks with an empty body, and a start value that only the first one reads | half of the width is in the fourth saved register, half of the height in the second | 148/159 | 130000 |
| `FountainPen_AutoAim__FP4MobyiP22FountainPenTargetEntryi` | 624 | a check before the loop that the target type has its test, which nothing reads | the registers of the counter and of the list are exchanged without it | 149/156 | 700 |
| `func_L01_00CBA8` | 620 | a test of the up axis for zero, whose answer nothing reads | the high half of the address of the vector is kept in a saved register over two calls | 130/155 | 900 |
| `GadgetBot_PlaceBotsAroundPlayer__Fb` | 600 | a test of the direction for zero, whose answer nothing reads | the address of the bot of the player is copied into a second register for the rest of the loop | 148/150 | 45 |
| `LevelMusic_Start__FP4Moby` | 564 | when the moby becomes the current one of its channel, its state is looked up if it has a music, and nothing reads the result | the address of the channel's entry for this store sits in the register of a first argument | 132/141 | 20 |
| `SCRNMAP_RenderMapIcons__Fv` | 540 | the scale gets the zoom factor as a start value, which the loop replaces before every use | the high half of the address of the zoom factor is built again at both uses | 115/135 | 580 |
| `Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig_L01` | 516 | the last column of the matrix gets its start value, which the copy of the position replaces at once | the value 1 is loaded in front of the test of the new object, long before its first use | 107/129 | 14 |
| `JackOfAllTrades_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 500 | a test whether the hit was the last one, whose answer nothing reads | the address of the health copy is made behind the store of the health | 124/125 | 120 |
| `GAMEMAP_UpdateLoadedTexture__FUiUi` | 480 | two calls of a small function that always answers 0, and a second test for a texture in the function that fetches the pixels | the names of two pictures are in the data and nothing reads them, and a value that is always 0 is tested | 106/120 | 19 |
| `ElectricFloorSwitch_TurnOff__FP4Moby` | 444 | the test of the see-through flag, in front of an "or" that always sets the same bit | the registers and the order of the instructions round it; 199 sources hold the same helper, most of them with the visible test | 95/111 | 10 |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | the pointer to the particle is cleared after the particle is destroyed | the branch round the store and a second register for the pointer; 20 sources hold the same macro | 105/109 | 9 |
| `OperaPowerup_Init__FP4Moby` | 404 | the position is written back onto itself | two saved registers, and four float values alive at the same time | 88/101 | 1700 |
| `SCRNVENDOR_UpdateMoby__Fv` | 400 | a test looks whether the menu entry is for another gadget than the one shown last, and nothing reads its result | only the upper half of the address of the gadget shown last is formed early, and it is kept in a saved register up to the store at the end | 90/100 | 25 |
| `Balcony_Init__FP4Moby` | 392 | the test of the see-through flag, in front of an "or" that always sets the same bit | the order of two instructions; 199 sources hold the same helper, most of them with the visible test | 97/98 | 13 |
| `TimedButtonController_UpdateMainAnimSequence__FP4MobyPC32TimedButtonControllerSectionInfof` | 376 | two tests of the animation time whose answers nothing reads | a copy of the time in front of its store, and the address of the beat count in front of the load of the start beat | 89/94 | 250 |
| `BreakableBuilding_Init__FP4Moby` | 372 | the test of the see-through flag, in front of an "or" that always sets the same bit | the order of two instructions; 199 sources hold the same helper, most of them with the visible test | 91/93 | 17 |
| `Update__14MovingOnGroundf` | 372 | a second test behind the stop flag, whose answer nothing reads | the registers of the flags and of the mask | 87/93 | 32 |
| `HingedDoor_Init__FP4Moby` | 368 | the test of the see-through flag, in front of an "or" that always sets the same bit | the order of two instructions; 199 sources hold the same helper, most of them with the visible test | 91/92 | 14 |
| `KlunkKingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 360 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 89/90 | 14 |
| `OpenCurFile__19ApeZipDirectoryNode` | 336 | as in unzOpenCurrentFile of the public minizip library, a test for an unknown compression method sets the error code, which nothing reads afterwards | the store in front of the test stays in front of the loads behind it | 83/84 | 18 |
| `Dump__13ApeTBinMapMgr` | 332 | the sum of the memory gets a start value that nothing reads | the product goes through the LO register and not straight into its own | 79/83 | 1300 |
| `func_00194078` | 328 | a check of the size of the packet with an empty body | the number of quadwords, the source and the packet are each one register higher, and the counter is a copy of the number | 69/82 | 570 |
| `PiggyNormal_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 320 | the helper that compares two damage types takes both by address, so each is copied to memory and read back | the state of the pig is read into two registers instead of one | 68/80 | 12400 |
| `func_L01_00DA60` | 320 | behind the first request for the controller, a test looks at the first word of the camera driver and at the controller, and nothing reads its result | the upper half of the driver's address has a register of its own, which nothing else in the function explains | 70/80 | 25 |
| `Lvl01StatueArm_Update__FP4Mobyf` | 304 | a test whether the arm stands still, whose answer nothing reads | the number of the pose is held in two registers | 72/76 | 510 |
| `func_001448C8` | 284 | a start value of the result that is always replaced | the choice of the saved registers | 69/71 | 23 |
| `JackChaseBomb_Explode__FP4Moby` | 256 | the helper that destroys the bomb gets the address of the pointer to it | the place of the bomb is read again behind the stores of the raised place | 51/64 | 10 |
| `ArenaMolotovCocktail_GrowTrigger__FP4Moby` | 240 | the position of the trigger is copied onto itself by the helper that sets a trigger | the choice of the registers; SetTrigger holds the same helper with a visible copy | 43/60 | 9 |
| `func_L01_07CEA0` | 228 | a loop over the pages between the first and the last, of which this pool has none | the order of two instructions | 55/57 | 14 |
| `RemoveEmptyChannels__17ApeAnimCompositor` | 196 | before the array gets its new size, the room for it is worked out, and nothing reads the result | the address of the array is made in the register of the first argument and copied from there to the saved one | 47/49 | 20 |
| `func_00113CF0` | 188 | the step of a count behind a store, which nothing reads again | a second register that holds the old count | 40/47 | 240 |
| `func_001287E8` | 172 | a check with an empty body for a value that is not a number | the exponent and the bits of the value have each other's register | 41/43 | 211 |
| `func_0018F188` | 168 | the tests for "b" and "t" of newlib, whose bodies are empty on this system | the first argument still has its register behind the switch | 24/42 | 480 |
| `func_FE_0412B0` | 132 | the quote that ends the token is stepped over like the first one, although neither the position nor the length is used after it | the way the loop is entered, and the constant of the closing bracket, which is loaded again for every character | 20/33 | 18 |
| `HandleDamage__10ArenaEnterf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby` | 116 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the arguments of the flash are all set behind the store of the new health, and none in front of it | 23/29 | 25 |
| `Begin__10NoWalkFall` | 104 | the animation is stored over itself by a helper that sets and starts an animation | the registers of the call that starts the animation; another function holds the same two statements with a visible store | 23/26 | 10 |
| `KlunkGadgetbot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 100 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 24/25 | 20 |
| `GLOBALVARS_SetFXVolume__Ff` | 40 | the range of the argument is checked, and nothing reads the result | the settings are looked up behind the multiplication and not in front of it | 7/10 | 20 |
| `GLOBALVARS_SetMusicVolume__Ff` | 40 | a check that the volume lies between 0 and 1, whose answer nothing reads | the conversion of the volume stands in a block of its own and its constant in a second register | 8/10 | 13 |
| `func_FE_00F3C8` | 36 | a second comparison that is always true | a branch, where the function without the test is compiled without one | 7/9 | 10 |
| `func_L01_1B8350` | 24 | the mesh of the form is stored back in its own place | two tests whose results nothing uses | 4/6 | 16 |

## One variable for several values

The retail code keeps the values in one register, one after the other, and no
form with a variable of its own for each value matches. The table holds the
sources reviewed since the decision. Older sources may use the form as well; seven of them
have a helper for the length of a vector whose local holds the squared length
first, and say so at the helper.

| Function | Bytes | Form | Trace | Without it | Forms |
| --- | ---: | --- | --- | ---: | ---: |
| `func_00120250` | 6,116 | the number of pixels of a run, then the doubled pixel | both are in one register | 1459/1529 | 350 |
| `GadgetBot_DrawHUD__FPC18DRAW_RenderContextPv` | 2,180 | the squared length of a vector, then the factor that scales it | both are in one register | 526/545 | 11 |
| `func_001270B0` | 2,120 | the misalignment of the target, the number of bytes up to the boundary, then the end address of the copy | all three are in $s3 | 525/530 | 14 |
| `func_00128DA8` | 1,240 | the time that the bytes should take, then the clock | both are in $s1 | 165/310 | 3509 |
| `DSAMP_LoadFile__FPCcPP4VEC3PUi` | 1,048 | the number of lines, which gives the room, then the number of points read | both are in $s7, although lower registers are free in the first pass | 225/262 | 145 |
| `CreateSphere__14AglSubMeshUtilP11AglMaterialii` | 984 | the number of the ring, then the angle of the upper edge | the number is in $f20, the register of the later copy of the angle | 243/246 | 7300 |
| `func_00127B28` | 564 | the misalignment of the target, the number of bytes up to the boundary, then the end address | all three are in $t0 | 136/141 | 24 |
| `func_001278F8` | 560 | the misalignment of the target, the number of bytes up to the boundary, then the end address | all three are in $a3 | 135/140 | 40 |
| `func_00128A70` | 440 | the time that the bytes should take, then the clock | both are in $s1 | 103/110 | 10 |
| `func_00194078` | 328 | the size of the packet in bytes, then in quadwords | both are in $a1 | 71/82 | 789 |

## Single cases

Each form is accepted for this one source only.

| Function | Bytes | Form | Trace | Without it | Forms |
| --- | ---: | --- | --- | ---: | ---: |
| `Render__11ApeInstance` | 1,312 | the attribute `register_precision($20, 128)` | the retail code saves this one register in 128 bits; the attribute reproduces that, its cause is not known | 310/328 | 800 |
| `RenderMesh__Q218Shader_SAC_Skinned21AglShader_SAC_SkinnedR22AglSubMeshRenderParams` | 1,260 | the constant address 0x8000 in a variable that is set before the packet starts | the order of the two instructions that load the first two arguments | 313/315 | 75 |
| `func_00100D08` | 696 | the compiler option `-malign-loops=2` for this function | three empty instructions of the usual alignment are missing | 170/174 | 99000 |
| `func_00194078` | 328 | `volatile` on the words of a local copy of the packet | the number of the command is loaded twice from the copy on each path, and a branch slot stays empty in front of the second load | 77/82 | 1170 |

## The European release

A source under `src/pal/` keeps the form of the USA source that it comes from, and the tables above
count for both. One function needs a form that its USA source does not have.

| Function | Bytes | Form | Trace | Without it | Forms |
| --- | ---: | --- | --- | ---: | ---: |
| `FlamethrowerPen_Draw__FP4Moby` | 8,260 | the answer of the ground test passes through three small functions, and two of them test it again | the order of six saved values in the frame, in 49 instructions | 2016/2065 | 130 |
