# Forms that the retail code shows only through a trace

A matching source sometimes needs a declaration or an operation that leaves no
instruction of its own in the retail code. The maintainer accepted three such
forms on 2026-12-26 (`AGENTS.md`, "Source methods of the sibling projects"),
under conditions, and this page lists every function that uses one. The source
states the form in its header.

What this page does not claim: that the original source had exactly this text.
The retail code proves the trace, not the words. The third table is the
weakest: another text could leave the same trace.

"Without it" is the best result of the source without the form, with the
compiler of the function: instruction words that agree in their place, of all
words of the function.

## Variables and objects that only the stack frame shows

The frame of the retail function holds room that no instruction uses, and
nothing else explains it.

| Function | Bytes | Form | Trace | Without it |
| --- | ---: | --- | --- | ---: |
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
| `FireLine_Update__FP4Mobyf` | 1,496 | a vector that nothing uses | the frame has room for one more vector between two others that no instruction uses | 335/374 |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds 16 bytes between the vector of the push and the surface that no instruction uses | 212/259 |
| `MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii` | 824 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes that no instruction uses | 196/206 |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 141/192 |
| `MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby` | 764 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 176/191 |
| `MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi` | 760 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes between the low point of the ray and its length that no instruction uses | 169/190 |
| `MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby` | 648 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame begins with four bytes that no instruction uses | 139/162 |
| `MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby` | 644 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes between the low point of the ray and its length that no instruction uses | 142/161 |
| `MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory` | 620 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the four box corners that no instruction uses | 125/155 |
| `MOBYCOLL_ContactSphereWithWorld__FP16COL_ContactPointPC7MATRIX3PC4VEC3fiii` | 552 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 102/138 |
| `MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory` | 492 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 118/123 |
| `MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 488 | the search of the two grids is a member of a small object without data that has an empty inline destructor | the frame holds four bytes behind the two box corners that no instruction uses | 118/122 |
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

## Two cases or branches with one body

The compiler joined the two bodies, so the retail code holds them once. A trace
of both is left.

| Function | Bytes | Form | Trace | Without it |
| --- | ---: | --- | --- | ---: |
| `func_001551A8` | 10,260 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 2554/2565 |
| `SCRNINVENTORY_Update__Fv` | 1,960 | the same two statements for both item modes behind the button that opens the quick select mode | the mode is read and the number 1 is loaded, and nothing uses either | 486/490 |
| `func_00163250` | 1,508 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; two conversions to bytes stay apart | 124/377 |
| `GadgetBot_SmoothClampToFloor__FP4MobyPfT1` | 1,288 | two branches that set the mark and two that clear it | the choice of two saved registers counts the uses of two bodies of each kind | 305/322 |
| `EnemyCar_UpdateFire__FP4Moby20VehicleFormationFire` | 1,080 | the second kind of shot has a case with the same body as the default case | the number 2 is loaded and not used | 266/270 |
| `func_00151518` | 916 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 212/229 |
| `func_00143620` | 880 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 210/220 |
| `func_001518B0` | 824 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 196/206 |
| `MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby` | 764 | the tests of the two lists of primitives are two branches with the same body | the two lists are tested one after the other before one shared call, and the choice of the registers counts the uses of two bodies | 120/191 |
| `func_00166CF8` | 708 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the number 1 stays in a register over a call | 89/177 |
| `func_00171F20` | 512 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 105/128 |
| `func_00150D10` | 480 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 100/120 |
| `func_00152170` | 300 | the block formats 9 and 10 are two cases with the same statements | both formats have an entry in the switch table; the choice of the registers counts the uses of two bodies | 57/75 |
| `OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData` | 204 | the test of the type of the parent has two branches with one body | the name of the type is read and the value to compare with is built, but nothing is compared | 45/51 |
| `PLAYER_GetBaseMeleeDamage__FP6PLAYER` | 164 | two cases that return the same damage | the numbers 2 and 3 are tested one after the other, where cases with a common body are tested as a range | 39/41 |
| `GetDesiredState__14GadgetBotSwing` | 156 | two tests with the same body: ask for the default state | the first test jumps into the body of the second one; one joined condition builds a truth value first | 30/39 |
| `func_00162BF8` | 116 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 28/29 |
| `LEVEL_GetHeroSkinToLoad__Fv` | 108 | for one group of levels the number of the level is tested again, and both ways choose the same skin | a copy of the upper half of the address of the level number is left for the second read, and nothing uses it | 26/27 |
| `func_00162C70` | 88 | the second result is tested although both ways return 0 | the return of 0 stands twice, once in the slot of the first branch | 21/22 |

## Operations without effect that the compiler removed

The last resort: a test, a copy or a calculation whose result nothing uses. It
leaves an indirect trace, such as a saved register that nothing reads or the
order of two instructions. "Forms" is the number of really different other
forms that were compiled without a match.

| Function | Bytes | Form | Trace | Without it | Forms |
| --- | ---: | --- | --- | ---: | ---: |
| `PLAYER_StrafeJointMod_Callback__FP6PLAYERbN31f` | 3,012 | an angle that nothing reads gets its sign, and in the other branch a second angle is stored and never read | the angle is measured and thrown away; the register of the dot product counts one more use; a zero is loaded again | 729/753 | 11 |
| `RenderMenuLayer__Fv` | 1,852 | behind the menus the length of the first list is read once more and, when it is not zero, the mission of the selected line is taken as the one to show at the bottom; the current mission replaces it before it is read | a saved register is stored and restored without any use, and the address of that length sits in another register at the start | 456/463 | 40 |
| `VehicleMissile_Update__FP4Mobyf` | 1,696 | the helper that turns the missile compares two floats, and its caller does not use the result | a register is copied after the first call of a block and not at its end, which a comparison of floats behind the last call explains | 422/424 | 10 |
| `WrenchShared_ThrowCycle__FP12WrenchSharedP4MobyT1PC18WrenchSharedParams` | 1,648 | behind the spin step, a check whether the spin has left the range from 0 to 1 has a result that nothing reads | the step of the phase starts behind the store of the spin, where the two would otherwise be mixed | 399/412 | 20 |
| `func_FE_0417E8` | 1,544 | a loop counter is set to zero where it is declared and again in the loop | the choice of two registers | 383/386 | 8 |
| `Evaluate__22ApeAnimAddOperatorNodef` | 1,440 | a loop counter is set to zero where it is declared and again in the loop | the choice of the registers | 336/360 | 8 |
| `Update__28HenchbotGondola_ChargeAttackf` | 1,400 | after the explosion the flag that says whether a gondola was touched is worked out once more and never read | the flag and another value have their two saved registers the other way round than they would if the flag's last use were the test in front of the explosion | 343/350 | 30 |
| `CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff_L03` | 1,072 | the fourth component of the position is set to one twice | the one store stands in front of the three other components; those of two axes are set twice in the retail code | 263/268 | 11 |
| `Update__22SensorDogState_Correctf` | 1,056 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of the registers; the first call of the helper has a visible copy | 249/264 | 9 |
| `Klunk_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 960 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 239/240 | 14 |
| `TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby_L03` | 908 | the fourth component of the position is set to one twice | the one store stands in front of the three other components; those of two axes are set twice in the retail code | 222/227 | 11 |
| `UpdateWorldData__21ApePointMassBoneJoint` | 864 | the direction is assigned to itself after it is made one unit long | the register of an address; two other vector functions of this source are used in the same way with a visible copy | 214/216 | 10 |
| `Update__16WaitressSurprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `Update__17GemGuard_Surprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `Update__20CasinoGuard_Surprisef` | 728 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 161/182 | 9 |
| `Update__21SensorDogState_GetHitf` | 720 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 158/180 | 9 |
| `Update__18CasinoGuard_GetHitf` | 692 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 150/173 | 9 |
| `Update__21CasinoTouristSurprisef` | 692 | the old direction is copied onto itself by the helper that normalizes a vector or takes another one | the choice of two registers, which counts the uses of the old direction; the first call of the helper has a visible copy | 150/173 | 9 |
| `LASERBOLTBASE_ReflectInSphere__FPC4VEC3f` | 688 | a direction that is too short is copied onto itself by the helper that normalizes a vector | the registers and the order of the instructions round the test | 144/172 | 10 |
| `GCSLETTER_FleeStateUpdate__FPv` | 640 | the forward vector of the frame is copied onto itself by the helper that completes a frame | the choice of the registers | 143/160 | 9 |
| `LevelMusic_Start__FP4Moby` | 564 | when the moby becomes the current one of its channel, its state is looked up if it has a music, and nothing reads the result | the address of the channel's entry for this store sits in the register of a first argument | 132/141 | 20 |
| `ElectricFloorSwitch_TurnOff__FP4Moby` | 444 | the test of the see-through flag, in front of an "or" that always sets the same bit | the registers and the order of the instructions round it; 199 sources hold the same helper, most of them with the visible test | 95/111 | 10 |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | the pointer to the particle is cleared after the particle is destroyed | the branch round the store and a second register for the pointer; 20 sources hold the same macro | 105/109 | 9 |
| `SCRNVENDOR_UpdateMoby__Fv` | 400 | a test looks whether the menu entry is for another gadget than the one shown last, and nothing reads its result | only the upper half of the address of the gadget shown last is formed early, and it is kept in a saved register up to the store at the end | 90/100 | 25 |
| `Balcony_Init__FP4Moby` | 392 | the test of the see-through flag, in front of an "or" that always sets the same bit | the order of two instructions; 199 sources hold the same helper, most of them with the visible test | 97/98 | 13 |
| `HingedDoor_Init__FP4Moby` | 368 | the test of the see-through flag, in front of an "or" that always sets the same bit | the order of two instructions; 199 sources hold the same helper, most of them with the visible test | 91/92 | 14 |
| `KlunkKingpin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 360 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 89/90 | 14 |
| `OpenCurFile__19ApeZipDirectoryNode` | 336 | as in unzOpenCurrentFile of the public minizip library, a test for an unknown compression method sets the error code, which nothing reads afterwards | the store in front of the test stays in front of the loads behind it | 83/84 | 18 |
| `func_L01_00DA60` | 320 | behind the first request for the controller, a test looks at the first word of the camera driver and at the controller, and nothing reads its result | the upper half of the driver's address has a register of its own, which nothing else in the function explains | 70/80 | 25 |
| `JackChaseBomb_Explode__FP4Moby` | 256 | the helper that destroys the bomb gets the address of the pointer to it | the place of the bomb is read again behind the stores of the raised place | 51/64 | 10 |
| `ArenaMolotovCocktail_GrowTrigger__FP4Moby` | 240 | the position of the trigger is copied onto itself by the helper that sets a trigger | the choice of the registers; SetTrigger holds the same helper with a visible copy | 43/60 | 9 |
| `RemoveEmptyChannels__17ApeAnimCompositor` | 196 | before the array gets its new size, the room for it is worked out, and nothing reads the result | the address of the array is made in the register of the first argument and copied from there to the saved one | 47/49 | 20 |
| `func_FE_0412B0` | 132 | the quote that ends the token is stepped over like the first one, although neither the position nor the length is used after it | the way the loop is entered, and the constant of the closing bracket, which is loaded again for every character | 20/33 | 18 |
| `HandleDamage__10ArenaEnterf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby` | 116 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the arguments of the flash are all set behind the store of the new health, and none in front of it | 23/29 | 25 |
| `Begin__10NoWalkFall` | 104 | the animation is stored over itself by a helper that sets and starts an animation | the registers of the call that starts the animation; another function holds the same two statements with a visible store | 23/26 | 10 |
| `KlunkGadgetbot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0` | 100 | when the damage is more than the health, it is cut to the health there was, and nothing reads it after that | the new health is stored in front of its comparison with zero, and not behind it | 24/25 | 20 |
| `GLOBALVARS_SetFXVolume__Ff` | 40 | the range of the argument is checked, and nothing reads the result | the settings are looked up behind the multiplication and not in front of it | 7/10 | 20 |
| `func_FE_00F3C8` | 36 | a second comparison that is always true | a branch, where the function without the test is compiled without one | 7/9 | 10 |
