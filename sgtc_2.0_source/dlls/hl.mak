# Microsoft Developer Studio Generated NMAKE File, Based on hl.dsp
!IF "$(CFG)" == ""
CFG=hl - Win32 Release
!MESSAGE No configuration specified. Defaulting to hl - Win32 Release.
!ENDIF 

!IF "$(CFG)" != "hl - Win32 Release" && "$(CFG)" != "hl - Win32 Debug" && "$(CFG)" != "hl - Win32 Profile"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "hl.mak" CFG="hl - Win32 Release"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "hl - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "hl - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "hl - Win32 Profile" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 

!IF  "$(CFG)" == "hl - Win32 Release"

OUTDIR=.\Releasehl
INTDIR=.\Releasehl
# Begin Custom Macros
OutDir=.\Releasehl
# End Custom Macros

ALL : "$(OUTDIR)\hl.dll" "$(OUTDIR)\hl.bsc"


CLEAN :
	-@erase "$(INTDIR)\aflock.obj"
	-@erase "$(INTDIR)\aflock.sbr"
	-@erase "$(INTDIR)\agrunt.obj"
	-@erase "$(INTDIR)\agrunt.sbr"
	-@erase "$(INTDIR)\airtank.obj"
	-@erase "$(INTDIR)\airtank.sbr"
	-@erase "$(INTDIR)\animating.obj"
	-@erase "$(INTDIR)\animating.sbr"
	-@erase "$(INTDIR)\animation.obj"
	-@erase "$(INTDIR)\animation.sbr"
	-@erase "$(INTDIR)\apache.obj"
	-@erase "$(INTDIR)\apache.sbr"
	-@erase "$(INTDIR)\barnacle.obj"
	-@erase "$(INTDIR)\barnacle.sbr"
	-@erase "$(INTDIR)\barney.obj"
	-@erase "$(INTDIR)\barney.sbr"
	-@erase "$(INTDIR)\batonsupplice.obj"
	-@erase "$(INTDIR)\batonsupplice.sbr"
	-@erase "$(INTDIR)\bigmomma.obj"
	-@erase "$(INTDIR)\bigmomma.sbr"
	-@erase "$(INTDIR)\bloater.obj"
	-@erase "$(INTDIR)\bloater.sbr"
	-@erase "$(INTDIR)\bmodels.obj"
	-@erase "$(INTDIR)\bmodels.sbr"
	-@erase "$(INTDIR)\bullsquid.obj"
	-@erase "$(INTDIR)\bullsquid.sbr"
	-@erase "$(INTDIR)\buttons.obj"
	-@erase "$(INTDIR)\buttons.sbr"
	-@erase "$(INTDIR)\cbase.obj"
	-@erase "$(INTDIR)\cbase.sbr"
	-@erase "$(INTDIR)\client.obj"
	-@erase "$(INTDIR)\client.sbr"
	-@erase "$(INTDIR)\combat.obj"
	-@erase "$(INTDIR)\combat.sbr"
	-@erase "$(INTDIR)\controller.obj"
	-@erase "$(INTDIR)\controller.sbr"
	-@erase "$(INTDIR)\copyright1.obj"
	-@erase "$(INTDIR)\copyright1.sbr"
	-@erase "$(INTDIR)\copyright10.obj"
	-@erase "$(INTDIR)\copyright10.sbr"
	-@erase "$(INTDIR)\copyright11.obj"
	-@erase "$(INTDIR)\copyright11.sbr"
	-@erase "$(INTDIR)\copyright12.obj"
	-@erase "$(INTDIR)\copyright12.sbr"
	-@erase "$(INTDIR)\copyright13.obj"
	-@erase "$(INTDIR)\copyright13.sbr"
	-@erase "$(INTDIR)\copyright14.obj"
	-@erase "$(INTDIR)\copyright14.sbr"
	-@erase "$(INTDIR)\copyright15.obj"
	-@erase "$(INTDIR)\copyright15.sbr"
	-@erase "$(INTDIR)\copyright16.obj"
	-@erase "$(INTDIR)\copyright16.sbr"
	-@erase "$(INTDIR)\copyright17.obj"
	-@erase "$(INTDIR)\copyright17.sbr"
	-@erase "$(INTDIR)\copyright18.obj"
	-@erase "$(INTDIR)\copyright18.sbr"
	-@erase "$(INTDIR)\copyright19.obj"
	-@erase "$(INTDIR)\copyright19.sbr"
	-@erase "$(INTDIR)\copyright2.obj"
	-@erase "$(INTDIR)\copyright2.sbr"
	-@erase "$(INTDIR)\copyright20.obj"
	-@erase "$(INTDIR)\copyright20.sbr"
	-@erase "$(INTDIR)\copyright21.obj"
	-@erase "$(INTDIR)\copyright21.sbr"
	-@erase "$(INTDIR)\copyright22.obj"
	-@erase "$(INTDIR)\copyright22.sbr"
	-@erase "$(INTDIR)\copyright23.obj"
	-@erase "$(INTDIR)\copyright23.sbr"
	-@erase "$(INTDIR)\copyright24.obj"
	-@erase "$(INTDIR)\copyright24.sbr"
	-@erase "$(INTDIR)\copyright25.obj"
	-@erase "$(INTDIR)\copyright25.sbr"
	-@erase "$(INTDIR)\copyright26.obj"
	-@erase "$(INTDIR)\copyright26.sbr"
	-@erase "$(INTDIR)\copyright27.obj"
	-@erase "$(INTDIR)\copyright27.sbr"
	-@erase "$(INTDIR)\copyright28.obj"
	-@erase "$(INTDIR)\copyright28.sbr"
	-@erase "$(INTDIR)\copyright29.obj"
	-@erase "$(INTDIR)\copyright29.sbr"
	-@erase "$(INTDIR)\copyright3.obj"
	-@erase "$(INTDIR)\copyright3.sbr"
	-@erase "$(INTDIR)\copyright30.obj"
	-@erase "$(INTDIR)\copyright30.sbr"
	-@erase "$(INTDIR)\copyright31.obj"
	-@erase "$(INTDIR)\copyright31.sbr"
	-@erase "$(INTDIR)\copyright32.obj"
	-@erase "$(INTDIR)\copyright32.sbr"
	-@erase "$(INTDIR)\copyright33.obj"
	-@erase "$(INTDIR)\copyright33.sbr"
	-@erase "$(INTDIR)\copyright34.obj"
	-@erase "$(INTDIR)\copyright34.sbr"
	-@erase "$(INTDIR)\copyright35.obj"
	-@erase "$(INTDIR)\copyright35.sbr"
	-@erase "$(INTDIR)\copyright36.obj"
	-@erase "$(INTDIR)\copyright36.sbr"
	-@erase "$(INTDIR)\copyright37.obj"
	-@erase "$(INTDIR)\copyright37.sbr"
	-@erase "$(INTDIR)\copyright38.obj"
	-@erase "$(INTDIR)\copyright38.sbr"
	-@erase "$(INTDIR)\copyright39.obj"
	-@erase "$(INTDIR)\copyright39.sbr"
	-@erase "$(INTDIR)\copyright4.obj"
	-@erase "$(INTDIR)\copyright4.sbr"
	-@erase "$(INTDIR)\copyright40.obj"
	-@erase "$(INTDIR)\copyright40.sbr"
	-@erase "$(INTDIR)\copyright41.obj"
	-@erase "$(INTDIR)\copyright41.sbr"
	-@erase "$(INTDIR)\copyright42.obj"
	-@erase "$(INTDIR)\copyright42.sbr"
	-@erase "$(INTDIR)\copyright43.obj"
	-@erase "$(INTDIR)\copyright43.sbr"
	-@erase "$(INTDIR)\copyright44.obj"
	-@erase "$(INTDIR)\copyright44.sbr"
	-@erase "$(INTDIR)\copyright45.obj"
	-@erase "$(INTDIR)\copyright45.sbr"
	-@erase "$(INTDIR)\copyright46.obj"
	-@erase "$(INTDIR)\copyright46.sbr"
	-@erase "$(INTDIR)\copyright47.obj"
	-@erase "$(INTDIR)\copyright47.sbr"
	-@erase "$(INTDIR)\copyright48.obj"
	-@erase "$(INTDIR)\copyright48.sbr"
	-@erase "$(INTDIR)\copyright49.obj"
	-@erase "$(INTDIR)\copyright49.sbr"
	-@erase "$(INTDIR)\copyright5.obj"
	-@erase "$(INTDIR)\copyright5.sbr"
	-@erase "$(INTDIR)\copyright6.obj"
	-@erase "$(INTDIR)\copyright6.sbr"
	-@erase "$(INTDIR)\copyright7.obj"
	-@erase "$(INTDIR)\copyright7.sbr"
	-@erase "$(INTDIR)\copyright8.obj"
	-@erase "$(INTDIR)\copyright8.sbr"
	-@erase "$(INTDIR)\copyright9.obj"
	-@erase "$(INTDIR)\copyright9.sbr"
	-@erase "$(INTDIR)\coujaf.obj"
	-@erase "$(INTDIR)\coujaf.sbr"
	-@erase "$(INTDIR)\couteau.obj"
	-@erase "$(INTDIR)\couteau.sbr"
	-@erase "$(INTDIR)\defaultai.obj"
	-@erase "$(INTDIR)\defaultai.sbr"
	-@erase "$(INTDIR)\deserteagle.obj"
	-@erase "$(INTDIR)\deserteagle.sbr"
	-@erase "$(INTDIR)\doors.obj"
	-@erase "$(INTDIR)\doors.sbr"
	-@erase "$(INTDIR)\effects.obj"
	-@erase "$(INTDIR)\effects.sbr"
	-@erase "$(INTDIR)\egon.obj"
	-@erase "$(INTDIR)\egon.sbr"
	-@erase "$(INTDIR)\explode.obj"
	-@erase "$(INTDIR)\explode.sbr"
	-@erase "$(INTDIR)\flashbang.obj"
	-@erase "$(INTDIR)\flashbang.sbr"
	-@erase "$(INTDIR)\flyingmonster.obj"
	-@erase "$(INTDIR)\flyingmonster.sbr"
	-@erase "$(INTDIR)\func_break.obj"
	-@erase "$(INTDIR)\func_break.sbr"
	-@erase "$(INTDIR)\func_tank.obj"
	-@erase "$(INTDIR)\func_tank.sbr"
	-@erase "$(INTDIR)\gacgoa.obj"
	-@erase "$(INTDIR)\gacgoa.sbr"
	-@erase "$(INTDIR)\game.obj"
	-@erase "$(INTDIR)\game.sbr"
	-@erase "$(INTDIR)\gamerules.obj"
	-@erase "$(INTDIR)\gamerules.sbr"
	-@erase "$(INTDIR)\gargantua.obj"
	-@erase "$(INTDIR)\gargantua.sbr"
	-@erase "$(INTDIR)\genericmonster.obj"
	-@erase "$(INTDIR)\genericmonster.sbr"
	-@erase "$(INTDIR)\ggrenade.obj"
	-@erase "$(INTDIR)\ggrenade.sbr"
	-@erase "$(INTDIR)\globals.obj"
	-@erase "$(INTDIR)\globals.sbr"
	-@erase "$(INTDIR)\gman.obj"
	-@erase "$(INTDIR)\gman.sbr"
	-@erase "$(INTDIR)\goaregen.obj"
	-@erase "$(INTDIR)\goaregen.sbr"
	-@erase "$(INTDIR)\h_ai.obj"
	-@erase "$(INTDIR)\h_ai.sbr"
	-@erase "$(INTDIR)\h_battery.obj"
	-@erase "$(INTDIR)\h_battery.sbr"
	-@erase "$(INTDIR)\h_cine.obj"
	-@erase "$(INTDIR)\h_cine.sbr"
	-@erase "$(INTDIR)\h_cycler.obj"
	-@erase "$(INTDIR)\h_cycler.sbr"
	-@erase "$(INTDIR)\h_export.obj"
	-@erase "$(INTDIR)\h_export.sbr"
	-@erase "$(INTDIR)\handgrenade.obj"
	-@erase "$(INTDIR)\handgrenade.sbr"
	-@erase "$(INTDIR)\hassassin.obj"
	-@erase "$(INTDIR)\hassassin.sbr"
	-@erase "$(INTDIR)\headcrab.obj"
	-@erase "$(INTDIR)\headcrab.sbr"
	-@erase "$(INTDIR)\healthkit.obj"
	-@erase "$(INTDIR)\healthkit.sbr"
	-@erase "$(INTDIR)\hgrunt.obj"
	-@erase "$(INTDIR)\hgrunt.sbr"
	-@erase "$(INTDIR)\hl_wpn_glock.obj"
	-@erase "$(INTDIR)\hl_wpn_glock.sbr"
	-@erase "$(INTDIR)\hornet.obj"
	-@erase "$(INTDIR)\hornet.sbr"
	-@erase "$(INTDIR)\houndeye.obj"
	-@erase "$(INTDIR)\houndeye.sbr"
	-@erase "$(INTDIR)\ichthyosaur.obj"
	-@erase "$(INTDIR)\ichthyosaur.sbr"
	-@erase "$(INTDIR)\invis_weap.obj"
	-@erase "$(INTDIR)\invis_weap.sbr"
	-@erase "$(INTDIR)\islave.obj"
	-@erase "$(INTDIR)\islave.sbr"
	-@erase "$(INTDIR)\items.obj"
	-@erase "$(INTDIR)\items.sbr"
	-@erase "$(INTDIR)\kamakazi.obj"
	-@erase "$(INTDIR)\kamakazi.sbr"
	-@erase "$(INTDIR)\lance.obj"
	-@erase "$(INTDIR)\lance.sbr"
	-@erase "$(INTDIR)\larve.obj"
	-@erase "$(INTDIR)\larve.sbr"
	-@erase "$(INTDIR)\leech.obj"
	-@erase "$(INTDIR)\leech.sbr"
	-@erase "$(INTDIR)\lights.obj"
	-@erase "$(INTDIR)\lights.sbr"
	-@erase "$(INTDIR)\m16.obj"
	-@erase "$(INTDIR)\m16.sbr"
	-@erase "$(INTDIR)\maindieu.obj"
	-@erase "$(INTDIR)\maindieu.sbr"
	-@erase "$(INTDIR)\maprules.obj"
	-@erase "$(INTDIR)\maprules.sbr"
	-@erase "$(INTDIR)\medic.obj"
	-@erase "$(INTDIR)\medic.sbr"
	-@erase "$(INTDIR)\monstermaker.obj"
	-@erase "$(INTDIR)\monstermaker.sbr"
	-@erase "$(INTDIR)\monsters.obj"
	-@erase "$(INTDIR)\monsters.sbr"
	-@erase "$(INTDIR)\monsterstate.obj"
	-@erase "$(INTDIR)\monsterstate.sbr"
	-@erase "$(INTDIR)\mortar.obj"
	-@erase "$(INTDIR)\mortar.sbr"
	-@erase "$(INTDIR)\mp5.obj"
	-@erase "$(INTDIR)\mp5.sbr"
	-@erase "$(INTDIR)\multiplay_gamerules.obj"
	-@erase "$(INTDIR)\multiplay_gamerules.sbr"
	-@erase "$(INTDIR)\mustardgrenade.obj"
	-@erase "$(INTDIR)\mustardgrenade.sbr"
	-@erase "$(INTDIR)\narcogren.obj"
	-@erase "$(INTDIR)\narcogren.sbr"
	-@erase "$(INTDIR)\nervegrenade.obj"
	-@erase "$(INTDIR)\nervegrenade.sbr"
	-@erase "$(INTDIR)\nihilanth.obj"
	-@erase "$(INTDIR)\nihilanth.sbr"
	-@erase "$(INTDIR)\nodes.obj"
	-@erase "$(INTDIR)\nodes.sbr"
	-@erase "$(INTDIR)\observer.obj"
	-@erase "$(INTDIR)\observer.sbr"
	-@erase "$(INTDIR)\osprey.obj"
	-@erase "$(INTDIR)\osprey.sbr"
	-@erase "$(INTDIR)\p90.obj"
	-@erase "$(INTDIR)\p90.sbr"
	-@erase "$(INTDIR)\pathcorner.obj"
	-@erase "$(INTDIR)\pathcorner.sbr"
	-@erase "$(INTDIR)\plane.obj"
	-@erase "$(INTDIR)\plane.sbr"
	-@erase "$(INTDIR)\plats.obj"
	-@erase "$(INTDIR)\plats.sbr"
	-@erase "$(INTDIR)\player.obj"
	-@erase "$(INTDIR)\player.sbr"
	-@erase "$(INTDIR)\pm_debug.obj"
	-@erase "$(INTDIR)\pm_debug.sbr"
	-@erase "$(INTDIR)\pm_math.obj"
	-@erase "$(INTDIR)\pm_math.sbr"
	-@erase "$(INTDIR)\pm_shared.obj"
	-@erase "$(INTDIR)\pm_shared.sbr"
	-@erase "$(INTDIR)\psg1.obj"
	-@erase "$(INTDIR)\psg1.sbr"
	-@erase "$(INTDIR)\rat.obj"
	-@erase "$(INTDIR)\rat.sbr"
	-@erase "$(INTDIR)\reetou.obj"
	-@erase "$(INTDIR)\reetou.sbr"
	-@erase "$(INTDIR)\replic_move.obj"
	-@erase "$(INTDIR)\replic_move.sbr"
	-@erase "$(INTDIR)\replic_weapon.obj"
	-@erase "$(INTDIR)\replic_weapon.sbr"
	-@erase "$(INTDIR)\replicateur.obj"
	-@erase "$(INTDIR)\replicateur.sbr"
	-@erase "$(INTDIR)\replicator.obj"
	-@erase "$(INTDIR)\replicator.sbr"
	-@erase "$(INTDIR)\roach.obj"
	-@erase "$(INTDIR)\roach.sbr"
	-@erase "$(INTDIR)\rpg.obj"
	-@erase "$(INTDIR)\rpg.sbr"
	-@erase "$(INTDIR)\satchel.obj"
	-@erase "$(INTDIR)\satchel.sbr"
	-@erase "$(INTDIR)\schedule.obj"
	-@erase "$(INTDIR)\schedule.sbr"
	-@erase "$(INTDIR)\scientist.obj"
	-@erase "$(INTDIR)\scientist.sbr"
	-@erase "$(INTDIR)\scripted.obj"
	-@erase "$(INTDIR)\scripted.sbr"
	-@erase "$(INTDIR)\sgtc_entities.obj"
	-@erase "$(INTDIR)\sgtc_entities.sbr"
	-@erase "$(INTDIR)\sgtc_replicateurs.obj"
	-@erase "$(INTDIR)\sgtc_replicateurs.sbr"
	-@erase "$(INTDIR)\shield.obj"
	-@erase "$(INTDIR)\shield.sbr"
	-@erase "$(INTDIR)\shotgun.obj"
	-@erase "$(INTDIR)\shotgun.sbr"
	-@erase "$(INTDIR)\singleplay_gamerules.obj"
	-@erase "$(INTDIR)\singleplay_gamerules.sbr"
	-@erase "$(INTDIR)\skill.obj"
	-@erase "$(INTDIR)\skill.sbr"
	-@erase "$(INTDIR)\smokenade.obj"
	-@erase "$(INTDIR)\smokenade.sbr"
	-@erase "$(INTDIR)\sound.obj"
	-@erase "$(INTDIR)\sound.sbr"
	-@erase "$(INTDIR)\soundent.obj"
	-@erase "$(INTDIR)\soundent.sbr"
	-@erase "$(INTDIR)\spectateur.obj"
	-@erase "$(INTDIR)\spectateur.sbr"
	-@erase "$(INTDIR)\spectator.obj"
	-@erase "$(INTDIR)\spectator.sbr"
	-@erase "$(INTDIR)\squadmonster.obj"
	-@erase "$(INTDIR)\squadmonster.sbr"
	-@erase "$(INTDIR)\stargate_invisi.obj"
	-@erase "$(INTDIR)\stargate_invisi.sbr"
	-@erase "$(INTDIR)\stargate_replic.obj"
	-@erase "$(INTDIR)\stargate_replic.sbr"
	-@erase "$(INTDIR)\stargate_replicateur.obj"
	-@erase "$(INTDIR)\stargate_replicateur.sbr"
	-@erase "$(INTDIR)\stargate_teamdm.obj"
	-@erase "$(INTDIR)\stargate_teamdm.sbr"
	-@erase "$(INTDIR)\stargate_unas.obj"
	-@erase "$(INTDIR)\stargate_unas.sbr"
	-@erase "$(INTDIR)\subs.obj"
	-@erase "$(INTDIR)\subs.sbr"
	-@erase "$(INTDIR)\tac.obj"
	-@erase "$(INTDIR)\tac.sbr"
	-@erase "$(INTDIR)\talkmonster.obj"
	-@erase "$(INTDIR)\talkmonster.sbr"
	-@erase "$(INTDIR)\teamplay_gamerules.obj"
	-@erase "$(INTDIR)\teamplay_gamerules.sbr"
	-@erase "$(INTDIR)\tempmonster.obj"
	-@erase "$(INTDIR)\tempmonster.sbr"
	-@erase "$(INTDIR)\tentacle.obj"
	-@erase "$(INTDIR)\tentacle.sbr"
	-@erase "$(INTDIR)\token.obj"
	-@erase "$(INTDIR)\token.sbr"
	-@erase "$(INTDIR)\triggers.obj"
	-@erase "$(INTDIR)\triggers.sbr"
	-@erase "$(INTDIR)\tripmine.obj"
	-@erase "$(INTDIR)\tripmine.sbr"
	-@erase "$(INTDIR)\turret.obj"
	-@erase "$(INTDIR)\turret.sbr"
	-@erase "$(INTDIR)\util.obj"
	-@erase "$(INTDIR)\util.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(INTDIR)\voice_gamemgr.obj"
	-@erase "$(INTDIR)\voice_gamemgr.sbr"
	-@erase "$(INTDIR)\weapons.obj"
	-@erase "$(INTDIR)\weapons.sbr"
	-@erase "$(INTDIR)\world.obj"
	-@erase "$(INTDIR)\world.sbr"
	-@erase "$(INTDIR)\xen.obj"
	-@erase "$(INTDIR)\xen.sbr"
	-@erase "$(INTDIR)\zat.obj"
	-@erase "$(INTDIR)\zat.sbr"
	-@erase "$(INTDIR)\zatarc.obj"
	-@erase "$(INTDIR)\zatarc.sbr"
	-@erase "$(INTDIR)\zombie.obj"
	-@erase "$(INTDIR)\zombie.sbr"
	-@erase "$(OUTDIR)\hl.bsc"
	-@erase "$(OUTDIR)\hl.dll"
	-@erase "$(OUTDIR)\hl.exp"
	-@erase "$(OUTDIR)\hl.lib"
	-@erase "$(OUTDIR)\hl.map"
	-@erase "$(OUTDIR)\hl.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /G5 /MT /W3 /Zi /O2 /I "..\dlls" /I "..\engine" /I "..\common" /I "..\pm_shared" /I "..\game_shared" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "QUIVER" /D "VOXEL" /D "QUAKE2" /D "VALVE_DLL" /D "CLIENT_WEAPONS" /Fr"$(INTDIR)\\" /Fp"$(INTDIR)\hl.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC=rc.exe
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\hl.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\copyright1.sbr" \
	"$(INTDIR)\copyright10.sbr" \
	"$(INTDIR)\copyright11.sbr" \
	"$(INTDIR)\copyright12.sbr" \
	"$(INTDIR)\copyright13.sbr" \
	"$(INTDIR)\copyright14.sbr" \
	"$(INTDIR)\copyright15.sbr" \
	"$(INTDIR)\copyright16.sbr" \
	"$(INTDIR)\copyright17.sbr" \
	"$(INTDIR)\copyright18.sbr" \
	"$(INTDIR)\copyright19.sbr" \
	"$(INTDIR)\copyright2.sbr" \
	"$(INTDIR)\copyright20.sbr" \
	"$(INTDIR)\copyright21.sbr" \
	"$(INTDIR)\copyright22.sbr" \
	"$(INTDIR)\copyright23.sbr" \
	"$(INTDIR)\copyright24.sbr" \
	"$(INTDIR)\copyright25.sbr" \
	"$(INTDIR)\copyright26.sbr" \
	"$(INTDIR)\copyright27.sbr" \
	"$(INTDIR)\copyright28.sbr" \
	"$(INTDIR)\copyright29.sbr" \
	"$(INTDIR)\copyright3.sbr" \
	"$(INTDIR)\copyright30.sbr" \
	"$(INTDIR)\copyright31.sbr" \
	"$(INTDIR)\copyright32.sbr" \
	"$(INTDIR)\copyright33.sbr" \
	"$(INTDIR)\copyright34.sbr" \
	"$(INTDIR)\copyright35.sbr" \
	"$(INTDIR)\copyright36.sbr" \
	"$(INTDIR)\copyright37.sbr" \
	"$(INTDIR)\copyright38.sbr" \
	"$(INTDIR)\copyright39.sbr" \
	"$(INTDIR)\copyright4.sbr" \
	"$(INTDIR)\copyright40.sbr" \
	"$(INTDIR)\copyright41.sbr" \
	"$(INTDIR)\copyright42.sbr" \
	"$(INTDIR)\copyright43.sbr" \
	"$(INTDIR)\copyright44.sbr" \
	"$(INTDIR)\copyright45.sbr" \
	"$(INTDIR)\copyright46.sbr" \
	"$(INTDIR)\copyright47.sbr" \
	"$(INTDIR)\copyright48.sbr" \
	"$(INTDIR)\copyright49.sbr" \
	"$(INTDIR)\copyright5.sbr" \
	"$(INTDIR)\copyright6.sbr" \
	"$(INTDIR)\copyright7.sbr" \
	"$(INTDIR)\copyright8.sbr" \
	"$(INTDIR)\copyright9.sbr" \
	"$(INTDIR)\aflock.sbr" \
	"$(INTDIR)\agrunt.sbr" \
	"$(INTDIR)\airtank.sbr" \
	"$(INTDIR)\animating.sbr" \
	"$(INTDIR)\animation.sbr" \
	"$(INTDIR)\apache.sbr" \
	"$(INTDIR)\barnacle.sbr" \
	"$(INTDIR)\barney.sbr" \
	"$(INTDIR)\batonsupplice.sbr" \
	"$(INTDIR)\bigmomma.sbr" \
	"$(INTDIR)\bloater.sbr" \
	"$(INTDIR)\bmodels.sbr" \
	"$(INTDIR)\bullsquid.sbr" \
	"$(INTDIR)\buttons.sbr" \
	"$(INTDIR)\cbase.sbr" \
	"$(INTDIR)\client.sbr" \
	"$(INTDIR)\combat.sbr" \
	"$(INTDIR)\controller.sbr" \
	"$(INTDIR)\coujaf.sbr" \
	"$(INTDIR)\couteau.sbr" \
	"$(INTDIR)\defaultai.sbr" \
	"$(INTDIR)\deserteagle.sbr" \
	"$(INTDIR)\doors.sbr" \
	"$(INTDIR)\effects.sbr" \
	"$(INTDIR)\egon.sbr" \
	"$(INTDIR)\explode.sbr" \
	"$(INTDIR)\flashbang.sbr" \
	"$(INTDIR)\flyingmonster.sbr" \
	"$(INTDIR)\func_break.sbr" \
	"$(INTDIR)\func_tank.sbr" \
	"$(INTDIR)\gacgoa.sbr" \
	"$(INTDIR)\game.sbr" \
	"$(INTDIR)\gamerules.sbr" \
	"$(INTDIR)\gargantua.sbr" \
	"$(INTDIR)\genericmonster.sbr" \
	"$(INTDIR)\ggrenade.sbr" \
	"$(INTDIR)\globals.sbr" \
	"$(INTDIR)\gman.sbr" \
	"$(INTDIR)\goaregen.sbr" \
	"$(INTDIR)\h_ai.sbr" \
	"$(INTDIR)\h_battery.sbr" \
	"$(INTDIR)\h_cine.sbr" \
	"$(INTDIR)\h_cycler.sbr" \
	"$(INTDIR)\h_export.sbr" \
	"$(INTDIR)\handgrenade.sbr" \
	"$(INTDIR)\hassassin.sbr" \
	"$(INTDIR)\headcrab.sbr" \
	"$(INTDIR)\healthkit.sbr" \
	"$(INTDIR)\hgrunt.sbr" \
	"$(INTDIR)\hl_wpn_glock.sbr" \
	"$(INTDIR)\hornet.sbr" \
	"$(INTDIR)\houndeye.sbr" \
	"$(INTDIR)\ichthyosaur.sbr" \
	"$(INTDIR)\invis_weap.sbr" \
	"$(INTDIR)\islave.sbr" \
	"$(INTDIR)\items.sbr" \
	"$(INTDIR)\kamakazi.sbr" \
	"$(INTDIR)\lance.sbr" \
	"$(INTDIR)\larve.sbr" \
	"$(INTDIR)\leech.sbr" \
	"$(INTDIR)\lights.sbr" \
	"$(INTDIR)\m16.sbr" \
	"$(INTDIR)\maindieu.sbr" \
	"$(INTDIR)\maprules.sbr" \
	"$(INTDIR)\medic.sbr" \
	"$(INTDIR)\monstermaker.sbr" \
	"$(INTDIR)\monsters.sbr" \
	"$(INTDIR)\monsterstate.sbr" \
	"$(INTDIR)\mortar.sbr" \
	"$(INTDIR)\mp5.sbr" \
	"$(INTDIR)\multiplay_gamerules.sbr" \
	"$(INTDIR)\mustardgrenade.sbr" \
	"$(INTDIR)\narcogren.sbr" \
	"$(INTDIR)\nervegrenade.sbr" \
	"$(INTDIR)\nihilanth.sbr" \
	"$(INTDIR)\nodes.sbr" \
	"$(INTDIR)\observer.sbr" \
	"$(INTDIR)\osprey.sbr" \
	"$(INTDIR)\p90.sbr" \
	"$(INTDIR)\pathcorner.sbr" \
	"$(INTDIR)\plane.sbr" \
	"$(INTDIR)\plats.sbr" \
	"$(INTDIR)\player.sbr" \
	"$(INTDIR)\pm_debug.sbr" \
	"$(INTDIR)\pm_math.sbr" \
	"$(INTDIR)\pm_shared.sbr" \
	"$(INTDIR)\psg1.sbr" \
	"$(INTDIR)\rat.sbr" \
	"$(INTDIR)\reetou.sbr" \
	"$(INTDIR)\replic_move.sbr" \
	"$(INTDIR)\replic_weapon.sbr" \
	"$(INTDIR)\replicateur.sbr" \
	"$(INTDIR)\replicator.sbr" \
	"$(INTDIR)\roach.sbr" \
	"$(INTDIR)\rpg.sbr" \
	"$(INTDIR)\satchel.sbr" \
	"$(INTDIR)\schedule.sbr" \
	"$(INTDIR)\scientist.sbr" \
	"$(INTDIR)\scripted.sbr" \
	"$(INTDIR)\sgtc_entities.sbr" \
	"$(INTDIR)\sgtc_replicateurs.sbr" \
	"$(INTDIR)\shield.sbr" \
	"$(INTDIR)\shotgun.sbr" \
	"$(INTDIR)\singleplay_gamerules.sbr" \
	"$(INTDIR)\skill.sbr" \
	"$(INTDIR)\smokenade.sbr" \
	"$(INTDIR)\sound.sbr" \
	"$(INTDIR)\soundent.sbr" \
	"$(INTDIR)\spectateur.sbr" \
	"$(INTDIR)\spectator.sbr" \
	"$(INTDIR)\squadmonster.sbr" \
	"$(INTDIR)\stargate_invisi.sbr" \
	"$(INTDIR)\stargate_replic.sbr" \
	"$(INTDIR)\stargate_replicateur.sbr" \
	"$(INTDIR)\stargate_teamdm.sbr" \
	"$(INTDIR)\stargate_unas.sbr" \
	"$(INTDIR)\subs.sbr" \
	"$(INTDIR)\tac.sbr" \
	"$(INTDIR)\talkmonster.sbr" \
	"$(INTDIR)\teamplay_gamerules.sbr" \
	"$(INTDIR)\tempmonster.sbr" \
	"$(INTDIR)\tentacle.sbr" \
	"$(INTDIR)\token.sbr" \
	"$(INTDIR)\triggers.sbr" \
	"$(INTDIR)\tripmine.sbr" \
	"$(INTDIR)\turret.sbr" \
	"$(INTDIR)\util.sbr" \
	"$(INTDIR)\voice_gamemgr.sbr" \
	"$(INTDIR)\weapons.sbr" \
	"$(INTDIR)\world.sbr" \
	"$(INTDIR)\xen.sbr" \
	"$(INTDIR)\zat.sbr" \
	"$(INTDIR)\zatarc.sbr" \
	"$(INTDIR)\zombie.sbr"

"$(OUTDIR)\hl.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /subsystem:windows /dll /incremental:no /pdb:"$(OUTDIR)\hl.pdb" /map:"$(INTDIR)\hl.map" /debug /machine:I386 /def:".\hl.def" /out:"$(OUTDIR)\hl.dll" /implib:"$(OUTDIR)\hl.lib" 
LINK32_OBJS= \
	"$(INTDIR)\copyright1.obj" \
	"$(INTDIR)\copyright10.obj" \
	"$(INTDIR)\copyright11.obj" \
	"$(INTDIR)\copyright12.obj" \
	"$(INTDIR)\copyright13.obj" \
	"$(INTDIR)\copyright14.obj" \
	"$(INTDIR)\copyright15.obj" \
	"$(INTDIR)\copyright16.obj" \
	"$(INTDIR)\copyright17.obj" \
	"$(INTDIR)\copyright18.obj" \
	"$(INTDIR)\copyright19.obj" \
	"$(INTDIR)\copyright2.obj" \
	"$(INTDIR)\copyright20.obj" \
	"$(INTDIR)\copyright21.obj" \
	"$(INTDIR)\copyright22.obj" \
	"$(INTDIR)\copyright23.obj" \
	"$(INTDIR)\copyright24.obj" \
	"$(INTDIR)\copyright25.obj" \
	"$(INTDIR)\copyright26.obj" \
	"$(INTDIR)\copyright27.obj" \
	"$(INTDIR)\copyright28.obj" \
	"$(INTDIR)\copyright29.obj" \
	"$(INTDIR)\copyright3.obj" \
	"$(INTDIR)\copyright30.obj" \
	"$(INTDIR)\copyright31.obj" \
	"$(INTDIR)\copyright32.obj" \
	"$(INTDIR)\copyright33.obj" \
	"$(INTDIR)\copyright34.obj" \
	"$(INTDIR)\copyright35.obj" \
	"$(INTDIR)\copyright36.obj" \
	"$(INTDIR)\copyright37.obj" \
	"$(INTDIR)\copyright38.obj" \
	"$(INTDIR)\copyright39.obj" \
	"$(INTDIR)\copyright4.obj" \
	"$(INTDIR)\copyright40.obj" \
	"$(INTDIR)\copyright41.obj" \
	"$(INTDIR)\copyright42.obj" \
	"$(INTDIR)\copyright43.obj" \
	"$(INTDIR)\copyright44.obj" \
	"$(INTDIR)\copyright45.obj" \
	"$(INTDIR)\copyright46.obj" \
	"$(INTDIR)\copyright47.obj" \
	"$(INTDIR)\copyright48.obj" \
	"$(INTDIR)\copyright49.obj" \
	"$(INTDIR)\copyright5.obj" \
	"$(INTDIR)\copyright6.obj" \
	"$(INTDIR)\copyright7.obj" \
	"$(INTDIR)\copyright8.obj" \
	"$(INTDIR)\copyright9.obj" \
	"$(INTDIR)\aflock.obj" \
	"$(INTDIR)\agrunt.obj" \
	"$(INTDIR)\airtank.obj" \
	"$(INTDIR)\animating.obj" \
	"$(INTDIR)\animation.obj" \
	"$(INTDIR)\apache.obj" \
	"$(INTDIR)\barnacle.obj" \
	"$(INTDIR)\barney.obj" \
	"$(INTDIR)\batonsupplice.obj" \
	"$(INTDIR)\bigmomma.obj" \
	"$(INTDIR)\bloater.obj" \
	"$(INTDIR)\bmodels.obj" \
	"$(INTDIR)\bullsquid.obj" \
	"$(INTDIR)\buttons.obj" \
	"$(INTDIR)\cbase.obj" \
	"$(INTDIR)\client.obj" \
	"$(INTDIR)\combat.obj" \
	"$(INTDIR)\controller.obj" \
	"$(INTDIR)\coujaf.obj" \
	"$(INTDIR)\couteau.obj" \
	"$(INTDIR)\defaultai.obj" \
	"$(INTDIR)\deserteagle.obj" \
	"$(INTDIR)\doors.obj" \
	"$(INTDIR)\effects.obj" \
	"$(INTDIR)\egon.obj" \
	"$(INTDIR)\explode.obj" \
	"$(INTDIR)\flashbang.obj" \
	"$(INTDIR)\flyingmonster.obj" \
	"$(INTDIR)\func_break.obj" \
	"$(INTDIR)\func_tank.obj" \
	"$(INTDIR)\gacgoa.obj" \
	"$(INTDIR)\game.obj" \
	"$(INTDIR)\gamerules.obj" \
	"$(INTDIR)\gargantua.obj" \
	"$(INTDIR)\genericmonster.obj" \
	"$(INTDIR)\ggrenade.obj" \
	"$(INTDIR)\globals.obj" \
	"$(INTDIR)\gman.obj" \
	"$(INTDIR)\goaregen.obj" \
	"$(INTDIR)\h_ai.obj" \
	"$(INTDIR)\h_battery.obj" \
	"$(INTDIR)\h_cine.obj" \
	"$(INTDIR)\h_cycler.obj" \
	"$(INTDIR)\h_export.obj" \
	"$(INTDIR)\handgrenade.obj" \
	"$(INTDIR)\hassassin.obj" \
	"$(INTDIR)\headcrab.obj" \
	"$(INTDIR)\healthkit.obj" \
	"$(INTDIR)\hgrunt.obj" \
	"$(INTDIR)\hl_wpn_glock.obj" \
	"$(INTDIR)\hornet.obj" \
	"$(INTDIR)\houndeye.obj" \
	"$(INTDIR)\ichthyosaur.obj" \
	"$(INTDIR)\invis_weap.obj" \
	"$(INTDIR)\islave.obj" \
	"$(INTDIR)\items.obj" \
	"$(INTDIR)\kamakazi.obj" \
	"$(INTDIR)\lance.obj" \
	"$(INTDIR)\larve.obj" \
	"$(INTDIR)\leech.obj" \
	"$(INTDIR)\lights.obj" \
	"$(INTDIR)\m16.obj" \
	"$(INTDIR)\maindieu.obj" \
	"$(INTDIR)\maprules.obj" \
	"$(INTDIR)\medic.obj" \
	"$(INTDIR)\monstermaker.obj" \
	"$(INTDIR)\monsters.obj" \
	"$(INTDIR)\monsterstate.obj" \
	"$(INTDIR)\mortar.obj" \
	"$(INTDIR)\mp5.obj" \
	"$(INTDIR)\multiplay_gamerules.obj" \
	"$(INTDIR)\mustardgrenade.obj" \
	"$(INTDIR)\narcogren.obj" \
	"$(INTDIR)\nervegrenade.obj" \
	"$(INTDIR)\nihilanth.obj" \
	"$(INTDIR)\nodes.obj" \
	"$(INTDIR)\observer.obj" \
	"$(INTDIR)\osprey.obj" \
	"$(INTDIR)\p90.obj" \
	"$(INTDIR)\pathcorner.obj" \
	"$(INTDIR)\plane.obj" \
	"$(INTDIR)\plats.obj" \
	"$(INTDIR)\player.obj" \
	"$(INTDIR)\pm_debug.obj" \
	"$(INTDIR)\pm_math.obj" \
	"$(INTDIR)\pm_shared.obj" \
	"$(INTDIR)\psg1.obj" \
	"$(INTDIR)\rat.obj" \
	"$(INTDIR)\reetou.obj" \
	"$(INTDIR)\replic_move.obj" \
	"$(INTDIR)\replic_weapon.obj" \
	"$(INTDIR)\replicateur.obj" \
	"$(INTDIR)\replicator.obj" \
	"$(INTDIR)\roach.obj" \
	"$(INTDIR)\rpg.obj" \
	"$(INTDIR)\satchel.obj" \
	"$(INTDIR)\schedule.obj" \
	"$(INTDIR)\scientist.obj" \
	"$(INTDIR)\scripted.obj" \
	"$(INTDIR)\sgtc_entities.obj" \
	"$(INTDIR)\sgtc_replicateurs.obj" \
	"$(INTDIR)\shield.obj" \
	"$(INTDIR)\shotgun.obj" \
	"$(INTDIR)\singleplay_gamerules.obj" \
	"$(INTDIR)\skill.obj" \
	"$(INTDIR)\smokenade.obj" \
	"$(INTDIR)\sound.obj" \
	"$(INTDIR)\soundent.obj" \
	"$(INTDIR)\spectateur.obj" \
	"$(INTDIR)\spectator.obj" \
	"$(INTDIR)\squadmonster.obj" \
	"$(INTDIR)\stargate_invisi.obj" \
	"$(INTDIR)\stargate_replic.obj" \
	"$(INTDIR)\stargate_replicateur.obj" \
	"$(INTDIR)\stargate_teamdm.obj" \
	"$(INTDIR)\stargate_unas.obj" \
	"$(INTDIR)\subs.obj" \
	"$(INTDIR)\tac.obj" \
	"$(INTDIR)\talkmonster.obj" \
	"$(INTDIR)\teamplay_gamerules.obj" \
	"$(INTDIR)\tempmonster.obj" \
	"$(INTDIR)\tentacle.obj" \
	"$(INTDIR)\token.obj" \
	"$(INTDIR)\triggers.obj" \
	"$(INTDIR)\tripmine.obj" \
	"$(INTDIR)\turret.obj" \
	"$(INTDIR)\util.obj" \
	"$(INTDIR)\voice_gamemgr.obj" \
	"$(INTDIR)\weapons.obj" \
	"$(INTDIR)\world.obj" \
	"$(INTDIR)\xen.obj" \
	"$(INTDIR)\zat.obj" \
	"$(INTDIR)\zatarc.obj" \
	"$(INTDIR)\zombie.obj"

"$(OUTDIR)\hl.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "hl - Win32 Debug"

OUTDIR=.\debughl
INTDIR=.\debughl
# Begin Custom Macros
OutDir=.\debughl
# End Custom Macros

ALL : "$(OUTDIR)\hl.dll" "$(OUTDIR)\hl.bsc"


CLEAN :
	-@erase "$(INTDIR)\aflock.obj"
	-@erase "$(INTDIR)\aflock.sbr"
	-@erase "$(INTDIR)\agrunt.obj"
	-@erase "$(INTDIR)\agrunt.sbr"
	-@erase "$(INTDIR)\airtank.obj"
	-@erase "$(INTDIR)\airtank.sbr"
	-@erase "$(INTDIR)\animating.obj"
	-@erase "$(INTDIR)\animating.sbr"
	-@erase "$(INTDIR)\animation.obj"
	-@erase "$(INTDIR)\animation.sbr"
	-@erase "$(INTDIR)\apache.obj"
	-@erase "$(INTDIR)\apache.sbr"
	-@erase "$(INTDIR)\barnacle.obj"
	-@erase "$(INTDIR)\barnacle.sbr"
	-@erase "$(INTDIR)\barney.obj"
	-@erase "$(INTDIR)\barney.sbr"
	-@erase "$(INTDIR)\batonsupplice.obj"
	-@erase "$(INTDIR)\batonsupplice.sbr"
	-@erase "$(INTDIR)\bigmomma.obj"
	-@erase "$(INTDIR)\bigmomma.sbr"
	-@erase "$(INTDIR)\bloater.obj"
	-@erase "$(INTDIR)\bloater.sbr"
	-@erase "$(INTDIR)\bmodels.obj"
	-@erase "$(INTDIR)\bmodels.sbr"
	-@erase "$(INTDIR)\bullsquid.obj"
	-@erase "$(INTDIR)\bullsquid.sbr"
	-@erase "$(INTDIR)\buttons.obj"
	-@erase "$(INTDIR)\buttons.sbr"
	-@erase "$(INTDIR)\cbase.obj"
	-@erase "$(INTDIR)\cbase.sbr"
	-@erase "$(INTDIR)\client.obj"
	-@erase "$(INTDIR)\client.sbr"
	-@erase "$(INTDIR)\combat.obj"
	-@erase "$(INTDIR)\combat.sbr"
	-@erase "$(INTDIR)\controller.obj"
	-@erase "$(INTDIR)\controller.sbr"
	-@erase "$(INTDIR)\copyright1.obj"
	-@erase "$(INTDIR)\copyright1.sbr"
	-@erase "$(INTDIR)\copyright10.obj"
	-@erase "$(INTDIR)\copyright10.sbr"
	-@erase "$(INTDIR)\copyright11.obj"
	-@erase "$(INTDIR)\copyright11.sbr"
	-@erase "$(INTDIR)\copyright12.obj"
	-@erase "$(INTDIR)\copyright12.sbr"
	-@erase "$(INTDIR)\copyright13.obj"
	-@erase "$(INTDIR)\copyright13.sbr"
	-@erase "$(INTDIR)\copyright14.obj"
	-@erase "$(INTDIR)\copyright14.sbr"
	-@erase "$(INTDIR)\copyright15.obj"
	-@erase "$(INTDIR)\copyright15.sbr"
	-@erase "$(INTDIR)\copyright16.obj"
	-@erase "$(INTDIR)\copyright16.sbr"
	-@erase "$(INTDIR)\copyright17.obj"
	-@erase "$(INTDIR)\copyright17.sbr"
	-@erase "$(INTDIR)\copyright18.obj"
	-@erase "$(INTDIR)\copyright18.sbr"
	-@erase "$(INTDIR)\copyright19.obj"
	-@erase "$(INTDIR)\copyright19.sbr"
	-@erase "$(INTDIR)\copyright2.obj"
	-@erase "$(INTDIR)\copyright2.sbr"
	-@erase "$(INTDIR)\copyright20.obj"
	-@erase "$(INTDIR)\copyright20.sbr"
	-@erase "$(INTDIR)\copyright21.obj"
	-@erase "$(INTDIR)\copyright21.sbr"
	-@erase "$(INTDIR)\copyright22.obj"
	-@erase "$(INTDIR)\copyright22.sbr"
	-@erase "$(INTDIR)\copyright23.obj"
	-@erase "$(INTDIR)\copyright23.sbr"
	-@erase "$(INTDIR)\copyright24.obj"
	-@erase "$(INTDIR)\copyright24.sbr"
	-@erase "$(INTDIR)\copyright25.obj"
	-@erase "$(INTDIR)\copyright25.sbr"
	-@erase "$(INTDIR)\copyright26.obj"
	-@erase "$(INTDIR)\copyright26.sbr"
	-@erase "$(INTDIR)\copyright27.obj"
	-@erase "$(INTDIR)\copyright27.sbr"
	-@erase "$(INTDIR)\copyright28.obj"
	-@erase "$(INTDIR)\copyright28.sbr"
	-@erase "$(INTDIR)\copyright29.obj"
	-@erase "$(INTDIR)\copyright29.sbr"
	-@erase "$(INTDIR)\copyright3.obj"
	-@erase "$(INTDIR)\copyright3.sbr"
	-@erase "$(INTDIR)\copyright30.obj"
	-@erase "$(INTDIR)\copyright30.sbr"
	-@erase "$(INTDIR)\copyright31.obj"
	-@erase "$(INTDIR)\copyright31.sbr"
	-@erase "$(INTDIR)\copyright32.obj"
	-@erase "$(INTDIR)\copyright32.sbr"
	-@erase "$(INTDIR)\copyright33.obj"
	-@erase "$(INTDIR)\copyright33.sbr"
	-@erase "$(INTDIR)\copyright34.obj"
	-@erase "$(INTDIR)\copyright34.sbr"
	-@erase "$(INTDIR)\copyright35.obj"
	-@erase "$(INTDIR)\copyright35.sbr"
	-@erase "$(INTDIR)\copyright36.obj"
	-@erase "$(INTDIR)\copyright36.sbr"
	-@erase "$(INTDIR)\copyright37.obj"
	-@erase "$(INTDIR)\copyright37.sbr"
	-@erase "$(INTDIR)\copyright38.obj"
	-@erase "$(INTDIR)\copyright38.sbr"
	-@erase "$(INTDIR)\copyright39.obj"
	-@erase "$(INTDIR)\copyright39.sbr"
	-@erase "$(INTDIR)\copyright4.obj"
	-@erase "$(INTDIR)\copyright4.sbr"
	-@erase "$(INTDIR)\copyright40.obj"
	-@erase "$(INTDIR)\copyright40.sbr"
	-@erase "$(INTDIR)\copyright41.obj"
	-@erase "$(INTDIR)\copyright41.sbr"
	-@erase "$(INTDIR)\copyright42.obj"
	-@erase "$(INTDIR)\copyright42.sbr"
	-@erase "$(INTDIR)\copyright43.obj"
	-@erase "$(INTDIR)\copyright43.sbr"
	-@erase "$(INTDIR)\copyright44.obj"
	-@erase "$(INTDIR)\copyright44.sbr"
	-@erase "$(INTDIR)\copyright45.obj"
	-@erase "$(INTDIR)\copyright45.sbr"
	-@erase "$(INTDIR)\copyright46.obj"
	-@erase "$(INTDIR)\copyright46.sbr"
	-@erase "$(INTDIR)\copyright47.obj"
	-@erase "$(INTDIR)\copyright47.sbr"
	-@erase "$(INTDIR)\copyright48.obj"
	-@erase "$(INTDIR)\copyright48.sbr"
	-@erase "$(INTDIR)\copyright49.obj"
	-@erase "$(INTDIR)\copyright49.sbr"
	-@erase "$(INTDIR)\copyright5.obj"
	-@erase "$(INTDIR)\copyright5.sbr"
	-@erase "$(INTDIR)\copyright6.obj"
	-@erase "$(INTDIR)\copyright6.sbr"
	-@erase "$(INTDIR)\copyright7.obj"
	-@erase "$(INTDIR)\copyright7.sbr"
	-@erase "$(INTDIR)\copyright8.obj"
	-@erase "$(INTDIR)\copyright8.sbr"
	-@erase "$(INTDIR)\copyright9.obj"
	-@erase "$(INTDIR)\copyright9.sbr"
	-@erase "$(INTDIR)\coujaf.obj"
	-@erase "$(INTDIR)\coujaf.sbr"
	-@erase "$(INTDIR)\couteau.obj"
	-@erase "$(INTDIR)\couteau.sbr"
	-@erase "$(INTDIR)\defaultai.obj"
	-@erase "$(INTDIR)\defaultai.sbr"
	-@erase "$(INTDIR)\deserteagle.obj"
	-@erase "$(INTDIR)\deserteagle.sbr"
	-@erase "$(INTDIR)\doors.obj"
	-@erase "$(INTDIR)\doors.sbr"
	-@erase "$(INTDIR)\effects.obj"
	-@erase "$(INTDIR)\effects.sbr"
	-@erase "$(INTDIR)\egon.obj"
	-@erase "$(INTDIR)\egon.sbr"
	-@erase "$(INTDIR)\explode.obj"
	-@erase "$(INTDIR)\explode.sbr"
	-@erase "$(INTDIR)\flashbang.obj"
	-@erase "$(INTDIR)\flashbang.sbr"
	-@erase "$(INTDIR)\flyingmonster.obj"
	-@erase "$(INTDIR)\flyingmonster.sbr"
	-@erase "$(INTDIR)\func_break.obj"
	-@erase "$(INTDIR)\func_break.sbr"
	-@erase "$(INTDIR)\func_tank.obj"
	-@erase "$(INTDIR)\func_tank.sbr"
	-@erase "$(INTDIR)\gacgoa.obj"
	-@erase "$(INTDIR)\gacgoa.sbr"
	-@erase "$(INTDIR)\game.obj"
	-@erase "$(INTDIR)\game.sbr"
	-@erase "$(INTDIR)\gamerules.obj"
	-@erase "$(INTDIR)\gamerules.sbr"
	-@erase "$(INTDIR)\gargantua.obj"
	-@erase "$(INTDIR)\gargantua.sbr"
	-@erase "$(INTDIR)\genericmonster.obj"
	-@erase "$(INTDIR)\genericmonster.sbr"
	-@erase "$(INTDIR)\ggrenade.obj"
	-@erase "$(INTDIR)\ggrenade.sbr"
	-@erase "$(INTDIR)\globals.obj"
	-@erase "$(INTDIR)\globals.sbr"
	-@erase "$(INTDIR)\gman.obj"
	-@erase "$(INTDIR)\gman.sbr"
	-@erase "$(INTDIR)\goaregen.obj"
	-@erase "$(INTDIR)\goaregen.sbr"
	-@erase "$(INTDIR)\h_ai.obj"
	-@erase "$(INTDIR)\h_ai.sbr"
	-@erase "$(INTDIR)\h_battery.obj"
	-@erase "$(INTDIR)\h_battery.sbr"
	-@erase "$(INTDIR)\h_cine.obj"
	-@erase "$(INTDIR)\h_cine.sbr"
	-@erase "$(INTDIR)\h_cycler.obj"
	-@erase "$(INTDIR)\h_cycler.sbr"
	-@erase "$(INTDIR)\h_export.obj"
	-@erase "$(INTDIR)\h_export.sbr"
	-@erase "$(INTDIR)\handgrenade.obj"
	-@erase "$(INTDIR)\handgrenade.sbr"
	-@erase "$(INTDIR)\hassassin.obj"
	-@erase "$(INTDIR)\hassassin.sbr"
	-@erase "$(INTDIR)\headcrab.obj"
	-@erase "$(INTDIR)\headcrab.sbr"
	-@erase "$(INTDIR)\healthkit.obj"
	-@erase "$(INTDIR)\healthkit.sbr"
	-@erase "$(INTDIR)\hgrunt.obj"
	-@erase "$(INTDIR)\hgrunt.sbr"
	-@erase "$(INTDIR)\hl_wpn_glock.obj"
	-@erase "$(INTDIR)\hl_wpn_glock.sbr"
	-@erase "$(INTDIR)\hornet.obj"
	-@erase "$(INTDIR)\hornet.sbr"
	-@erase "$(INTDIR)\houndeye.obj"
	-@erase "$(INTDIR)\houndeye.sbr"
	-@erase "$(INTDIR)\ichthyosaur.obj"
	-@erase "$(INTDIR)\ichthyosaur.sbr"
	-@erase "$(INTDIR)\invis_weap.obj"
	-@erase "$(INTDIR)\invis_weap.sbr"
	-@erase "$(INTDIR)\islave.obj"
	-@erase "$(INTDIR)\islave.sbr"
	-@erase "$(INTDIR)\items.obj"
	-@erase "$(INTDIR)\items.sbr"
	-@erase "$(INTDIR)\kamakazi.obj"
	-@erase "$(INTDIR)\kamakazi.sbr"
	-@erase "$(INTDIR)\lance.obj"
	-@erase "$(INTDIR)\lance.sbr"
	-@erase "$(INTDIR)\larve.obj"
	-@erase "$(INTDIR)\larve.sbr"
	-@erase "$(INTDIR)\leech.obj"
	-@erase "$(INTDIR)\leech.sbr"
	-@erase "$(INTDIR)\lights.obj"
	-@erase "$(INTDIR)\lights.sbr"
	-@erase "$(INTDIR)\m16.obj"
	-@erase "$(INTDIR)\m16.sbr"
	-@erase "$(INTDIR)\maindieu.obj"
	-@erase "$(INTDIR)\maindieu.sbr"
	-@erase "$(INTDIR)\maprules.obj"
	-@erase "$(INTDIR)\maprules.sbr"
	-@erase "$(INTDIR)\medic.obj"
	-@erase "$(INTDIR)\medic.sbr"
	-@erase "$(INTDIR)\monstermaker.obj"
	-@erase "$(INTDIR)\monstermaker.sbr"
	-@erase "$(INTDIR)\monsters.obj"
	-@erase "$(INTDIR)\monsters.sbr"
	-@erase "$(INTDIR)\monsterstate.obj"
	-@erase "$(INTDIR)\monsterstate.sbr"
	-@erase "$(INTDIR)\mortar.obj"
	-@erase "$(INTDIR)\mortar.sbr"
	-@erase "$(INTDIR)\mp5.obj"
	-@erase "$(INTDIR)\mp5.sbr"
	-@erase "$(INTDIR)\multiplay_gamerules.obj"
	-@erase "$(INTDIR)\multiplay_gamerules.sbr"
	-@erase "$(INTDIR)\mustardgrenade.obj"
	-@erase "$(INTDIR)\mustardgrenade.sbr"
	-@erase "$(INTDIR)\narcogren.obj"
	-@erase "$(INTDIR)\narcogren.sbr"
	-@erase "$(INTDIR)\nervegrenade.obj"
	-@erase "$(INTDIR)\nervegrenade.sbr"
	-@erase "$(INTDIR)\nihilanth.obj"
	-@erase "$(INTDIR)\nihilanth.sbr"
	-@erase "$(INTDIR)\nodes.obj"
	-@erase "$(INTDIR)\nodes.sbr"
	-@erase "$(INTDIR)\observer.obj"
	-@erase "$(INTDIR)\observer.sbr"
	-@erase "$(INTDIR)\osprey.obj"
	-@erase "$(INTDIR)\osprey.sbr"
	-@erase "$(INTDIR)\p90.obj"
	-@erase "$(INTDIR)\p90.sbr"
	-@erase "$(INTDIR)\pathcorner.obj"
	-@erase "$(INTDIR)\pathcorner.sbr"
	-@erase "$(INTDIR)\plane.obj"
	-@erase "$(INTDIR)\plane.sbr"
	-@erase "$(INTDIR)\plats.obj"
	-@erase "$(INTDIR)\plats.sbr"
	-@erase "$(INTDIR)\player.obj"
	-@erase "$(INTDIR)\player.sbr"
	-@erase "$(INTDIR)\pm_debug.obj"
	-@erase "$(INTDIR)\pm_debug.sbr"
	-@erase "$(INTDIR)\pm_math.obj"
	-@erase "$(INTDIR)\pm_math.sbr"
	-@erase "$(INTDIR)\pm_shared.obj"
	-@erase "$(INTDIR)\pm_shared.sbr"
	-@erase "$(INTDIR)\psg1.obj"
	-@erase "$(INTDIR)\psg1.sbr"
	-@erase "$(INTDIR)\rat.obj"
	-@erase "$(INTDIR)\rat.sbr"
	-@erase "$(INTDIR)\reetou.obj"
	-@erase "$(INTDIR)\reetou.sbr"
	-@erase "$(INTDIR)\replic_move.obj"
	-@erase "$(INTDIR)\replic_move.sbr"
	-@erase "$(INTDIR)\replic_weapon.obj"
	-@erase "$(INTDIR)\replic_weapon.sbr"
	-@erase "$(INTDIR)\replicateur.obj"
	-@erase "$(INTDIR)\replicateur.sbr"
	-@erase "$(INTDIR)\replicator.obj"
	-@erase "$(INTDIR)\replicator.sbr"
	-@erase "$(INTDIR)\roach.obj"
	-@erase "$(INTDIR)\roach.sbr"
	-@erase "$(INTDIR)\rpg.obj"
	-@erase "$(INTDIR)\rpg.sbr"
	-@erase "$(INTDIR)\satchel.obj"
	-@erase "$(INTDIR)\satchel.sbr"
	-@erase "$(INTDIR)\schedule.obj"
	-@erase "$(INTDIR)\schedule.sbr"
	-@erase "$(INTDIR)\scientist.obj"
	-@erase "$(INTDIR)\scientist.sbr"
	-@erase "$(INTDIR)\scripted.obj"
	-@erase "$(INTDIR)\scripted.sbr"
	-@erase "$(INTDIR)\sgtc_entities.obj"
	-@erase "$(INTDIR)\sgtc_entities.sbr"
	-@erase "$(INTDIR)\sgtc_replicateurs.obj"
	-@erase "$(INTDIR)\sgtc_replicateurs.sbr"
	-@erase "$(INTDIR)\shield.obj"
	-@erase "$(INTDIR)\shield.sbr"
	-@erase "$(INTDIR)\shotgun.obj"
	-@erase "$(INTDIR)\shotgun.sbr"
	-@erase "$(INTDIR)\singleplay_gamerules.obj"
	-@erase "$(INTDIR)\singleplay_gamerules.sbr"
	-@erase "$(INTDIR)\skill.obj"
	-@erase "$(INTDIR)\skill.sbr"
	-@erase "$(INTDIR)\smokenade.obj"
	-@erase "$(INTDIR)\smokenade.sbr"
	-@erase "$(INTDIR)\sound.obj"
	-@erase "$(INTDIR)\sound.sbr"
	-@erase "$(INTDIR)\soundent.obj"
	-@erase "$(INTDIR)\soundent.sbr"
	-@erase "$(INTDIR)\spectateur.obj"
	-@erase "$(INTDIR)\spectateur.sbr"
	-@erase "$(INTDIR)\spectator.obj"
	-@erase "$(INTDIR)\spectator.sbr"
	-@erase "$(INTDIR)\squadmonster.obj"
	-@erase "$(INTDIR)\squadmonster.sbr"
	-@erase "$(INTDIR)\stargate_invisi.obj"
	-@erase "$(INTDIR)\stargate_invisi.sbr"
	-@erase "$(INTDIR)\stargate_replic.obj"
	-@erase "$(INTDIR)\stargate_replic.sbr"
	-@erase "$(INTDIR)\stargate_replicateur.obj"
	-@erase "$(INTDIR)\stargate_replicateur.sbr"
	-@erase "$(INTDIR)\stargate_teamdm.obj"
	-@erase "$(INTDIR)\stargate_teamdm.sbr"
	-@erase "$(INTDIR)\stargate_unas.obj"
	-@erase "$(INTDIR)\stargate_unas.sbr"
	-@erase "$(INTDIR)\subs.obj"
	-@erase "$(INTDIR)\subs.sbr"
	-@erase "$(INTDIR)\tac.obj"
	-@erase "$(INTDIR)\tac.sbr"
	-@erase "$(INTDIR)\talkmonster.obj"
	-@erase "$(INTDIR)\talkmonster.sbr"
	-@erase "$(INTDIR)\teamplay_gamerules.obj"
	-@erase "$(INTDIR)\teamplay_gamerules.sbr"
	-@erase "$(INTDIR)\tempmonster.obj"
	-@erase "$(INTDIR)\tempmonster.sbr"
	-@erase "$(INTDIR)\tentacle.obj"
	-@erase "$(INTDIR)\tentacle.sbr"
	-@erase "$(INTDIR)\token.obj"
	-@erase "$(INTDIR)\token.sbr"
	-@erase "$(INTDIR)\triggers.obj"
	-@erase "$(INTDIR)\triggers.sbr"
	-@erase "$(INTDIR)\tripmine.obj"
	-@erase "$(INTDIR)\tripmine.sbr"
	-@erase "$(INTDIR)\turret.obj"
	-@erase "$(INTDIR)\turret.sbr"
	-@erase "$(INTDIR)\util.obj"
	-@erase "$(INTDIR)\util.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(INTDIR)\voice_gamemgr.obj"
	-@erase "$(INTDIR)\voice_gamemgr.sbr"
	-@erase "$(INTDIR)\weapons.obj"
	-@erase "$(INTDIR)\weapons.sbr"
	-@erase "$(INTDIR)\world.obj"
	-@erase "$(INTDIR)\world.sbr"
	-@erase "$(INTDIR)\xen.obj"
	-@erase "$(INTDIR)\xen.sbr"
	-@erase "$(INTDIR)\zat.obj"
	-@erase "$(INTDIR)\zat.sbr"
	-@erase "$(INTDIR)\zatarc.obj"
	-@erase "$(INTDIR)\zatarc.sbr"
	-@erase "$(INTDIR)\zombie.obj"
	-@erase "$(INTDIR)\zombie.sbr"
	-@erase "$(OUTDIR)\hl.bsc"
	-@erase "$(OUTDIR)\hl.dll"
	-@erase "$(OUTDIR)\hl.ilk"
	-@erase "$(OUTDIR)\hl.pdb"
	-@erase ".\Debug\hl.exp"
	-@erase ".\Debug\hl.lib"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /G5 /MTd /W3 /Gm /ZI /Od /I "..\dlls" /I "..\engine" /I "..\common" /I "..\game_shared" /I "..\pm_shared" /I "..\\" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "QUIVER" /D "VOXEL" /D "QUAKE2" /D "VALVE_DLL" /D "CLIENT_WEAPONS" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\hl.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "_DEBUG" /mktyplib203 /win32 
RSC=rc.exe
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\hl.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\copyright1.sbr" \
	"$(INTDIR)\copyright10.sbr" \
	"$(INTDIR)\copyright11.sbr" \
	"$(INTDIR)\copyright12.sbr" \
	"$(INTDIR)\copyright13.sbr" \
	"$(INTDIR)\copyright14.sbr" \
	"$(INTDIR)\copyright15.sbr" \
	"$(INTDIR)\copyright16.sbr" \
	"$(INTDIR)\copyright17.sbr" \
	"$(INTDIR)\copyright18.sbr" \
	"$(INTDIR)\copyright19.sbr" \
	"$(INTDIR)\copyright2.sbr" \
	"$(INTDIR)\copyright20.sbr" \
	"$(INTDIR)\copyright21.sbr" \
	"$(INTDIR)\copyright22.sbr" \
	"$(INTDIR)\copyright23.sbr" \
	"$(INTDIR)\copyright24.sbr" \
	"$(INTDIR)\copyright25.sbr" \
	"$(INTDIR)\copyright26.sbr" \
	"$(INTDIR)\copyright27.sbr" \
	"$(INTDIR)\copyright28.sbr" \
	"$(INTDIR)\copyright29.sbr" \
	"$(INTDIR)\copyright3.sbr" \
	"$(INTDIR)\copyright30.sbr" \
	"$(INTDIR)\copyright31.sbr" \
	"$(INTDIR)\copyright32.sbr" \
	"$(INTDIR)\copyright33.sbr" \
	"$(INTDIR)\copyright34.sbr" \
	"$(INTDIR)\copyright35.sbr" \
	"$(INTDIR)\copyright36.sbr" \
	"$(INTDIR)\copyright37.sbr" \
	"$(INTDIR)\copyright38.sbr" \
	"$(INTDIR)\copyright39.sbr" \
	"$(INTDIR)\copyright4.sbr" \
	"$(INTDIR)\copyright40.sbr" \
	"$(INTDIR)\copyright41.sbr" \
	"$(INTDIR)\copyright42.sbr" \
	"$(INTDIR)\copyright43.sbr" \
	"$(INTDIR)\copyright44.sbr" \
	"$(INTDIR)\copyright45.sbr" \
	"$(INTDIR)\copyright46.sbr" \
	"$(INTDIR)\copyright47.sbr" \
	"$(INTDIR)\copyright48.sbr" \
	"$(INTDIR)\copyright49.sbr" \
	"$(INTDIR)\copyright5.sbr" \
	"$(INTDIR)\copyright6.sbr" \
	"$(INTDIR)\copyright7.sbr" \
	"$(INTDIR)\copyright8.sbr" \
	"$(INTDIR)\copyright9.sbr" \
	"$(INTDIR)\aflock.sbr" \
	"$(INTDIR)\agrunt.sbr" \
	"$(INTDIR)\airtank.sbr" \
	"$(INTDIR)\animating.sbr" \
	"$(INTDIR)\animation.sbr" \
	"$(INTDIR)\apache.sbr" \
	"$(INTDIR)\barnacle.sbr" \
	"$(INTDIR)\barney.sbr" \
	"$(INTDIR)\batonsupplice.sbr" \
	"$(INTDIR)\bigmomma.sbr" \
	"$(INTDIR)\bloater.sbr" \
	"$(INTDIR)\bmodels.sbr" \
	"$(INTDIR)\bullsquid.sbr" \
	"$(INTDIR)\buttons.sbr" \
	"$(INTDIR)\cbase.sbr" \
	"$(INTDIR)\client.sbr" \
	"$(INTDIR)\combat.sbr" \
	"$(INTDIR)\controller.sbr" \
	"$(INTDIR)\coujaf.sbr" \
	"$(INTDIR)\couteau.sbr" \
	"$(INTDIR)\defaultai.sbr" \
	"$(INTDIR)\deserteagle.sbr" \
	"$(INTDIR)\doors.sbr" \
	"$(INTDIR)\effects.sbr" \
	"$(INTDIR)\egon.sbr" \
	"$(INTDIR)\explode.sbr" \
	"$(INTDIR)\flashbang.sbr" \
	"$(INTDIR)\flyingmonster.sbr" \
	"$(INTDIR)\func_break.sbr" \
	"$(INTDIR)\func_tank.sbr" \
	"$(INTDIR)\gacgoa.sbr" \
	"$(INTDIR)\game.sbr" \
	"$(INTDIR)\gamerules.sbr" \
	"$(INTDIR)\gargantua.sbr" \
	"$(INTDIR)\genericmonster.sbr" \
	"$(INTDIR)\ggrenade.sbr" \
	"$(INTDIR)\globals.sbr" \
	"$(INTDIR)\gman.sbr" \
	"$(INTDIR)\goaregen.sbr" \
	"$(INTDIR)\h_ai.sbr" \
	"$(INTDIR)\h_battery.sbr" \
	"$(INTDIR)\h_cine.sbr" \
	"$(INTDIR)\h_cycler.sbr" \
	"$(INTDIR)\h_export.sbr" \
	"$(INTDIR)\handgrenade.sbr" \
	"$(INTDIR)\hassassin.sbr" \
	"$(INTDIR)\headcrab.sbr" \
	"$(INTDIR)\healthkit.sbr" \
	"$(INTDIR)\hgrunt.sbr" \
	"$(INTDIR)\hl_wpn_glock.sbr" \
	"$(INTDIR)\hornet.sbr" \
	"$(INTDIR)\houndeye.sbr" \
	"$(INTDIR)\ichthyosaur.sbr" \
	"$(INTDIR)\invis_weap.sbr" \
	"$(INTDIR)\islave.sbr" \
	"$(INTDIR)\items.sbr" \
	"$(INTDIR)\kamakazi.sbr" \
	"$(INTDIR)\lance.sbr" \
	"$(INTDIR)\larve.sbr" \
	"$(INTDIR)\leech.sbr" \
	"$(INTDIR)\lights.sbr" \
	"$(INTDIR)\m16.sbr" \
	"$(INTDIR)\maindieu.sbr" \
	"$(INTDIR)\maprules.sbr" \
	"$(INTDIR)\medic.sbr" \
	"$(INTDIR)\monstermaker.sbr" \
	"$(INTDIR)\monsters.sbr" \
	"$(INTDIR)\monsterstate.sbr" \
	"$(INTDIR)\mortar.sbr" \
	"$(INTDIR)\mp5.sbr" \
	"$(INTDIR)\multiplay_gamerules.sbr" \
	"$(INTDIR)\mustardgrenade.sbr" \
	"$(INTDIR)\narcogren.sbr" \
	"$(INTDIR)\nervegrenade.sbr" \
	"$(INTDIR)\nihilanth.sbr" \
	"$(INTDIR)\nodes.sbr" \
	"$(INTDIR)\observer.sbr" \
	"$(INTDIR)\osprey.sbr" \
	"$(INTDIR)\p90.sbr" \
	"$(INTDIR)\pathcorner.sbr" \
	"$(INTDIR)\plane.sbr" \
	"$(INTDIR)\plats.sbr" \
	"$(INTDIR)\player.sbr" \
	"$(INTDIR)\pm_debug.sbr" \
	"$(INTDIR)\pm_math.sbr" \
	"$(INTDIR)\pm_shared.sbr" \
	"$(INTDIR)\psg1.sbr" \
	"$(INTDIR)\rat.sbr" \
	"$(INTDIR)\reetou.sbr" \
	"$(INTDIR)\replic_move.sbr" \
	"$(INTDIR)\replic_weapon.sbr" \
	"$(INTDIR)\replicateur.sbr" \
	"$(INTDIR)\replicator.sbr" \
	"$(INTDIR)\roach.sbr" \
	"$(INTDIR)\rpg.sbr" \
	"$(INTDIR)\satchel.sbr" \
	"$(INTDIR)\schedule.sbr" \
	"$(INTDIR)\scientist.sbr" \
	"$(INTDIR)\scripted.sbr" \
	"$(INTDIR)\sgtc_entities.sbr" \
	"$(INTDIR)\sgtc_replicateurs.sbr" \
	"$(INTDIR)\shield.sbr" \
	"$(INTDIR)\shotgun.sbr" \
	"$(INTDIR)\singleplay_gamerules.sbr" \
	"$(INTDIR)\skill.sbr" \
	"$(INTDIR)\smokenade.sbr" \
	"$(INTDIR)\sound.sbr" \
	"$(INTDIR)\soundent.sbr" \
	"$(INTDIR)\spectateur.sbr" \
	"$(INTDIR)\spectator.sbr" \
	"$(INTDIR)\squadmonster.sbr" \
	"$(INTDIR)\stargate_invisi.sbr" \
	"$(INTDIR)\stargate_replic.sbr" \
	"$(INTDIR)\stargate_replicateur.sbr" \
	"$(INTDIR)\stargate_teamdm.sbr" \
	"$(INTDIR)\stargate_unas.sbr" \
	"$(INTDIR)\subs.sbr" \
	"$(INTDIR)\tac.sbr" \
	"$(INTDIR)\talkmonster.sbr" \
	"$(INTDIR)\teamplay_gamerules.sbr" \
	"$(INTDIR)\tempmonster.sbr" \
	"$(INTDIR)\tentacle.sbr" \
	"$(INTDIR)\token.sbr" \
	"$(INTDIR)\triggers.sbr" \
	"$(INTDIR)\tripmine.sbr" \
	"$(INTDIR)\turret.sbr" \
	"$(INTDIR)\util.sbr" \
	"$(INTDIR)\voice_gamemgr.sbr" \
	"$(INTDIR)\weapons.sbr" \
	"$(INTDIR)\world.sbr" \
	"$(INTDIR)\xen.sbr" \
	"$(INTDIR)\zat.sbr" \
	"$(INTDIR)\zatarc.sbr" \
	"$(INTDIR)\zombie.sbr"

"$(OUTDIR)\hl.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=user32.lib advapi32.lib /nologo /subsystem:windows /dll /incremental:yes /pdb:"$(OUTDIR)\hl.pdb" /debug /machine:I386 /def:".\hl.def" /out:"$(OUTDIR)\hl.dll" /implib:".\Debug\hl.lib" 
LINK32_OBJS= \
	"$(INTDIR)\copyright1.obj" \
	"$(INTDIR)\copyright10.obj" \
	"$(INTDIR)\copyright11.obj" \
	"$(INTDIR)\copyright12.obj" \
	"$(INTDIR)\copyright13.obj" \
	"$(INTDIR)\copyright14.obj" \
	"$(INTDIR)\copyright15.obj" \
	"$(INTDIR)\copyright16.obj" \
	"$(INTDIR)\copyright17.obj" \
	"$(INTDIR)\copyright18.obj" \
	"$(INTDIR)\copyright19.obj" \
	"$(INTDIR)\copyright2.obj" \
	"$(INTDIR)\copyright20.obj" \
	"$(INTDIR)\copyright21.obj" \
	"$(INTDIR)\copyright22.obj" \
	"$(INTDIR)\copyright23.obj" \
	"$(INTDIR)\copyright24.obj" \
	"$(INTDIR)\copyright25.obj" \
	"$(INTDIR)\copyright26.obj" \
	"$(INTDIR)\copyright27.obj" \
	"$(INTDIR)\copyright28.obj" \
	"$(INTDIR)\copyright29.obj" \
	"$(INTDIR)\copyright3.obj" \
	"$(INTDIR)\copyright30.obj" \
	"$(INTDIR)\copyright31.obj" \
	"$(INTDIR)\copyright32.obj" \
	"$(INTDIR)\copyright33.obj" \
	"$(INTDIR)\copyright34.obj" \
	"$(INTDIR)\copyright35.obj" \
	"$(INTDIR)\copyright36.obj" \
	"$(INTDIR)\copyright37.obj" \
	"$(INTDIR)\copyright38.obj" \
	"$(INTDIR)\copyright39.obj" \
	"$(INTDIR)\copyright4.obj" \
	"$(INTDIR)\copyright40.obj" \
	"$(INTDIR)\copyright41.obj" \
	"$(INTDIR)\copyright42.obj" \
	"$(INTDIR)\copyright43.obj" \
	"$(INTDIR)\copyright44.obj" \
	"$(INTDIR)\copyright45.obj" \
	"$(INTDIR)\copyright46.obj" \
	"$(INTDIR)\copyright47.obj" \
	"$(INTDIR)\copyright48.obj" \
	"$(INTDIR)\copyright49.obj" \
	"$(INTDIR)\copyright5.obj" \
	"$(INTDIR)\copyright6.obj" \
	"$(INTDIR)\copyright7.obj" \
	"$(INTDIR)\copyright8.obj" \
	"$(INTDIR)\copyright9.obj" \
	"$(INTDIR)\aflock.obj" \
	"$(INTDIR)\agrunt.obj" \
	"$(INTDIR)\airtank.obj" \
	"$(INTDIR)\animating.obj" \
	"$(INTDIR)\animation.obj" \
	"$(INTDIR)\apache.obj" \
	"$(INTDIR)\barnacle.obj" \
	"$(INTDIR)\barney.obj" \
	"$(INTDIR)\batonsupplice.obj" \
	"$(INTDIR)\bigmomma.obj" \
	"$(INTDIR)\bloater.obj" \
	"$(INTDIR)\bmodels.obj" \
	"$(INTDIR)\bullsquid.obj" \
	"$(INTDIR)\buttons.obj" \
	"$(INTDIR)\cbase.obj" \
	"$(INTDIR)\client.obj" \
	"$(INTDIR)\combat.obj" \
	"$(INTDIR)\controller.obj" \
	"$(INTDIR)\coujaf.obj" \
	"$(INTDIR)\couteau.obj" \
	"$(INTDIR)\defaultai.obj" \
	"$(INTDIR)\deserteagle.obj" \
	"$(INTDIR)\doors.obj" \
	"$(INTDIR)\effects.obj" \
	"$(INTDIR)\egon.obj" \
	"$(INTDIR)\explode.obj" \
	"$(INTDIR)\flashbang.obj" \
	"$(INTDIR)\flyingmonster.obj" \
	"$(INTDIR)\func_break.obj" \
	"$(INTDIR)\func_tank.obj" \
	"$(INTDIR)\gacgoa.obj" \
	"$(INTDIR)\game.obj" \
	"$(INTDIR)\gamerules.obj" \
	"$(INTDIR)\gargantua.obj" \
	"$(INTDIR)\genericmonster.obj" \
	"$(INTDIR)\ggrenade.obj" \
	"$(INTDIR)\globals.obj" \
	"$(INTDIR)\gman.obj" \
	"$(INTDIR)\goaregen.obj" \
	"$(INTDIR)\h_ai.obj" \
	"$(INTDIR)\h_battery.obj" \
	"$(INTDIR)\h_cine.obj" \
	"$(INTDIR)\h_cycler.obj" \
	"$(INTDIR)\h_export.obj" \
	"$(INTDIR)\handgrenade.obj" \
	"$(INTDIR)\hassassin.obj" \
	"$(INTDIR)\headcrab.obj" \
	"$(INTDIR)\healthkit.obj" \
	"$(INTDIR)\hgrunt.obj" \
	"$(INTDIR)\hl_wpn_glock.obj" \
	"$(INTDIR)\hornet.obj" \
	"$(INTDIR)\houndeye.obj" \
	"$(INTDIR)\ichthyosaur.obj" \
	"$(INTDIR)\invis_weap.obj" \
	"$(INTDIR)\islave.obj" \
	"$(INTDIR)\items.obj" \
	"$(INTDIR)\kamakazi.obj" \
	"$(INTDIR)\lance.obj" \
	"$(INTDIR)\larve.obj" \
	"$(INTDIR)\leech.obj" \
	"$(INTDIR)\lights.obj" \
	"$(INTDIR)\m16.obj" \
	"$(INTDIR)\maindieu.obj" \
	"$(INTDIR)\maprules.obj" \
	"$(INTDIR)\medic.obj" \
	"$(INTDIR)\monstermaker.obj" \
	"$(INTDIR)\monsters.obj" \
	"$(INTDIR)\monsterstate.obj" \
	"$(INTDIR)\mortar.obj" \
	"$(INTDIR)\mp5.obj" \
	"$(INTDIR)\multiplay_gamerules.obj" \
	"$(INTDIR)\mustardgrenade.obj" \
	"$(INTDIR)\narcogren.obj" \
	"$(INTDIR)\nervegrenade.obj" \
	"$(INTDIR)\nihilanth.obj" \
	"$(INTDIR)\nodes.obj" \
	"$(INTDIR)\observer.obj" \
	"$(INTDIR)\osprey.obj" \
	"$(INTDIR)\p90.obj" \
	"$(INTDIR)\pathcorner.obj" \
	"$(INTDIR)\plane.obj" \
	"$(INTDIR)\plats.obj" \
	"$(INTDIR)\player.obj" \
	"$(INTDIR)\pm_debug.obj" \
	"$(INTDIR)\pm_math.obj" \
	"$(INTDIR)\pm_shared.obj" \
	"$(INTDIR)\psg1.obj" \
	"$(INTDIR)\rat.obj" \
	"$(INTDIR)\reetou.obj" \
	"$(INTDIR)\replic_move.obj" \
	"$(INTDIR)\replic_weapon.obj" \
	"$(INTDIR)\replicateur.obj" \
	"$(INTDIR)\replicator.obj" \
	"$(INTDIR)\roach.obj" \
	"$(INTDIR)\rpg.obj" \
	"$(INTDIR)\satchel.obj" \
	"$(INTDIR)\schedule.obj" \
	"$(INTDIR)\scientist.obj" \
	"$(INTDIR)\scripted.obj" \
	"$(INTDIR)\sgtc_entities.obj" \
	"$(INTDIR)\sgtc_replicateurs.obj" \
	"$(INTDIR)\shield.obj" \
	"$(INTDIR)\shotgun.obj" \
	"$(INTDIR)\singleplay_gamerules.obj" \
	"$(INTDIR)\skill.obj" \
	"$(INTDIR)\smokenade.obj" \
	"$(INTDIR)\sound.obj" \
	"$(INTDIR)\soundent.obj" \
	"$(INTDIR)\spectateur.obj" \
	"$(INTDIR)\spectator.obj" \
	"$(INTDIR)\squadmonster.obj" \
	"$(INTDIR)\stargate_invisi.obj" \
	"$(INTDIR)\stargate_replic.obj" \
	"$(INTDIR)\stargate_replicateur.obj" \
	"$(INTDIR)\stargate_teamdm.obj" \
	"$(INTDIR)\stargate_unas.obj" \
	"$(INTDIR)\subs.obj" \
	"$(INTDIR)\tac.obj" \
	"$(INTDIR)\talkmonster.obj" \
	"$(INTDIR)\teamplay_gamerules.obj" \
	"$(INTDIR)\tempmonster.obj" \
	"$(INTDIR)\tentacle.obj" \
	"$(INTDIR)\token.obj" \
	"$(INTDIR)\triggers.obj" \
	"$(INTDIR)\tripmine.obj" \
	"$(INTDIR)\turret.obj" \
	"$(INTDIR)\util.obj" \
	"$(INTDIR)\voice_gamemgr.obj" \
	"$(INTDIR)\weapons.obj" \
	"$(INTDIR)\world.obj" \
	"$(INTDIR)\xen.obj" \
	"$(INTDIR)\zat.obj" \
	"$(INTDIR)\zatarc.obj" \
	"$(INTDIR)\zombie.obj"

"$(OUTDIR)\hl.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

OUTDIR=.\Profilehl
INTDIR=.\Profilehl
# Begin Custom Macros
OutDir=.\Profilehl
# End Custom Macros

ALL : "$(OUTDIR)\hl.dll" "$(OUTDIR)\hl.bsc"


CLEAN :
	-@erase "$(INTDIR)\airtank.obj"
	-@erase "$(INTDIR)\airtank.sbr"
	-@erase "$(INTDIR)\animating.obj"
	-@erase "$(INTDIR)\animating.sbr"
	-@erase "$(INTDIR)\animation.obj"
	-@erase "$(INTDIR)\animation.sbr"
	-@erase "$(INTDIR)\batonsupplice.obj"
	-@erase "$(INTDIR)\batonsupplice.sbr"
	-@erase "$(INTDIR)\bmodels.obj"
	-@erase "$(INTDIR)\bmodels.sbr"
	-@erase "$(INTDIR)\buttons.obj"
	-@erase "$(INTDIR)\buttons.sbr"
	-@erase "$(INTDIR)\cbase.obj"
	-@erase "$(INTDIR)\cbase.sbr"
	-@erase "$(INTDIR)\client.obj"
	-@erase "$(INTDIR)\client.sbr"
	-@erase "$(INTDIR)\combat.obj"
	-@erase "$(INTDIR)\combat.sbr"
	-@erase "$(INTDIR)\copyright1.obj"
	-@erase "$(INTDIR)\copyright1.sbr"
	-@erase "$(INTDIR)\copyright10.obj"
	-@erase "$(INTDIR)\copyright10.sbr"
	-@erase "$(INTDIR)\copyright11.obj"
	-@erase "$(INTDIR)\copyright11.sbr"
	-@erase "$(INTDIR)\copyright12.obj"
	-@erase "$(INTDIR)\copyright12.sbr"
	-@erase "$(INTDIR)\copyright13.obj"
	-@erase "$(INTDIR)\copyright13.sbr"
	-@erase "$(INTDIR)\copyright14.obj"
	-@erase "$(INTDIR)\copyright14.sbr"
	-@erase "$(INTDIR)\copyright15.obj"
	-@erase "$(INTDIR)\copyright15.sbr"
	-@erase "$(INTDIR)\copyright16.obj"
	-@erase "$(INTDIR)\copyright16.sbr"
	-@erase "$(INTDIR)\copyright17.obj"
	-@erase "$(INTDIR)\copyright17.sbr"
	-@erase "$(INTDIR)\copyright18.obj"
	-@erase "$(INTDIR)\copyright18.sbr"
	-@erase "$(INTDIR)\copyright19.obj"
	-@erase "$(INTDIR)\copyright19.sbr"
	-@erase "$(INTDIR)\copyright2.obj"
	-@erase "$(INTDIR)\copyright2.sbr"
	-@erase "$(INTDIR)\copyright20.obj"
	-@erase "$(INTDIR)\copyright20.sbr"
	-@erase "$(INTDIR)\copyright21.obj"
	-@erase "$(INTDIR)\copyright21.sbr"
	-@erase "$(INTDIR)\copyright22.obj"
	-@erase "$(INTDIR)\copyright22.sbr"
	-@erase "$(INTDIR)\copyright23.obj"
	-@erase "$(INTDIR)\copyright23.sbr"
	-@erase "$(INTDIR)\copyright24.obj"
	-@erase "$(INTDIR)\copyright24.sbr"
	-@erase "$(INTDIR)\copyright25.obj"
	-@erase "$(INTDIR)\copyright25.sbr"
	-@erase "$(INTDIR)\copyright26.obj"
	-@erase "$(INTDIR)\copyright26.sbr"
	-@erase "$(INTDIR)\copyright27.obj"
	-@erase "$(INTDIR)\copyright27.sbr"
	-@erase "$(INTDIR)\copyright28.obj"
	-@erase "$(INTDIR)\copyright28.sbr"
	-@erase "$(INTDIR)\copyright29.obj"
	-@erase "$(INTDIR)\copyright29.sbr"
	-@erase "$(INTDIR)\copyright3.obj"
	-@erase "$(INTDIR)\copyright3.sbr"
	-@erase "$(INTDIR)\copyright30.obj"
	-@erase "$(INTDIR)\copyright30.sbr"
	-@erase "$(INTDIR)\copyright31.obj"
	-@erase "$(INTDIR)\copyright31.sbr"
	-@erase "$(INTDIR)\copyright32.obj"
	-@erase "$(INTDIR)\copyright32.sbr"
	-@erase "$(INTDIR)\copyright33.obj"
	-@erase "$(INTDIR)\copyright33.sbr"
	-@erase "$(INTDIR)\copyright34.obj"
	-@erase "$(INTDIR)\copyright34.sbr"
	-@erase "$(INTDIR)\copyright35.obj"
	-@erase "$(INTDIR)\copyright35.sbr"
	-@erase "$(INTDIR)\copyright36.obj"
	-@erase "$(INTDIR)\copyright36.sbr"
	-@erase "$(INTDIR)\copyright37.obj"
	-@erase "$(INTDIR)\copyright37.sbr"
	-@erase "$(INTDIR)\copyright38.obj"
	-@erase "$(INTDIR)\copyright38.sbr"
	-@erase "$(INTDIR)\copyright39.obj"
	-@erase "$(INTDIR)\copyright39.sbr"
	-@erase "$(INTDIR)\copyright4.obj"
	-@erase "$(INTDIR)\copyright4.sbr"
	-@erase "$(INTDIR)\copyright40.obj"
	-@erase "$(INTDIR)\copyright40.sbr"
	-@erase "$(INTDIR)\copyright41.obj"
	-@erase "$(INTDIR)\copyright41.sbr"
	-@erase "$(INTDIR)\copyright42.obj"
	-@erase "$(INTDIR)\copyright42.sbr"
	-@erase "$(INTDIR)\copyright43.obj"
	-@erase "$(INTDIR)\copyright43.sbr"
	-@erase "$(INTDIR)\copyright44.obj"
	-@erase "$(INTDIR)\copyright44.sbr"
	-@erase "$(INTDIR)\copyright45.obj"
	-@erase "$(INTDIR)\copyright45.sbr"
	-@erase "$(INTDIR)\copyright46.obj"
	-@erase "$(INTDIR)\copyright46.sbr"
	-@erase "$(INTDIR)\copyright47.obj"
	-@erase "$(INTDIR)\copyright47.sbr"
	-@erase "$(INTDIR)\copyright48.obj"
	-@erase "$(INTDIR)\copyright48.sbr"
	-@erase "$(INTDIR)\copyright49.obj"
	-@erase "$(INTDIR)\copyright49.sbr"
	-@erase "$(INTDIR)\copyright5.obj"
	-@erase "$(INTDIR)\copyright5.sbr"
	-@erase "$(INTDIR)\copyright6.obj"
	-@erase "$(INTDIR)\copyright6.sbr"
	-@erase "$(INTDIR)\copyright7.obj"
	-@erase "$(INTDIR)\copyright7.sbr"
	-@erase "$(INTDIR)\copyright8.obj"
	-@erase "$(INTDIR)\copyright8.sbr"
	-@erase "$(INTDIR)\copyright9.obj"
	-@erase "$(INTDIR)\copyright9.sbr"
	-@erase "$(INTDIR)\coujaf.obj"
	-@erase "$(INTDIR)\coujaf.sbr"
	-@erase "$(INTDIR)\couteau.obj"
	-@erase "$(INTDIR)\couteau.sbr"
	-@erase "$(INTDIR)\defaultai.obj"
	-@erase "$(INTDIR)\defaultai.sbr"
	-@erase "$(INTDIR)\deserteagle.obj"
	-@erase "$(INTDIR)\deserteagle.sbr"
	-@erase "$(INTDIR)\doors.obj"
	-@erase "$(INTDIR)\doors.sbr"
	-@erase "$(INTDIR)\effects.obj"
	-@erase "$(INTDIR)\effects.sbr"
	-@erase "$(INTDIR)\explode.obj"
	-@erase "$(INTDIR)\explode.sbr"
	-@erase "$(INTDIR)\flashbang.obj"
	-@erase "$(INTDIR)\flashbang.sbr"
	-@erase "$(INTDIR)\func_break.obj"
	-@erase "$(INTDIR)\func_break.sbr"
	-@erase "$(INTDIR)\func_tank.obj"
	-@erase "$(INTDIR)\func_tank.sbr"
	-@erase "$(INTDIR)\gacgoa.obj"
	-@erase "$(INTDIR)\gacgoa.sbr"
	-@erase "$(INTDIR)\game.obj"
	-@erase "$(INTDIR)\game.sbr"
	-@erase "$(INTDIR)\gamerules.obj"
	-@erase "$(INTDIR)\gamerules.sbr"
	-@erase "$(INTDIR)\ggrenade.obj"
	-@erase "$(INTDIR)\ggrenade.sbr"
	-@erase "$(INTDIR)\globals.obj"
	-@erase "$(INTDIR)\globals.sbr"
	-@erase "$(INTDIR)\goaregen.obj"
	-@erase "$(INTDIR)\goaregen.sbr"
	-@erase "$(INTDIR)\h_ai.obj"
	-@erase "$(INTDIR)\h_ai.sbr"
	-@erase "$(INTDIR)\h_battery.obj"
	-@erase "$(INTDIR)\h_battery.sbr"
	-@erase "$(INTDIR)\h_cycler.obj"
	-@erase "$(INTDIR)\h_cycler.sbr"
	-@erase "$(INTDIR)\h_export.obj"
	-@erase "$(INTDIR)\h_export.sbr"
	-@erase "$(INTDIR)\handgrenade.obj"
	-@erase "$(INTDIR)\handgrenade.sbr"
	-@erase "$(INTDIR)\healthkit.obj"
	-@erase "$(INTDIR)\healthkit.sbr"
	-@erase "$(INTDIR)\hl_wpn_glock.obj"
	-@erase "$(INTDIR)\hl_wpn_glock.sbr"
	-@erase "$(INTDIR)\invis_weap.obj"
	-@erase "$(INTDIR)\invis_weap.sbr"
	-@erase "$(INTDIR)\items.obj"
	-@erase "$(INTDIR)\items.sbr"
	-@erase "$(INTDIR)\kamakazi.obj"
	-@erase "$(INTDIR)\kamakazi.sbr"
	-@erase "$(INTDIR)\lance.obj"
	-@erase "$(INTDIR)\lance.sbr"
	-@erase "$(INTDIR)\larve.obj"
	-@erase "$(INTDIR)\larve.sbr"
	-@erase "$(INTDIR)\lights.obj"
	-@erase "$(INTDIR)\lights.sbr"
	-@erase "$(INTDIR)\m16.obj"
	-@erase "$(INTDIR)\m16.sbr"
	-@erase "$(INTDIR)\maindieu.obj"
	-@erase "$(INTDIR)\maindieu.sbr"
	-@erase "$(INTDIR)\maprules.obj"
	-@erase "$(INTDIR)\maprules.sbr"
	-@erase "$(INTDIR)\medic.obj"
	-@erase "$(INTDIR)\medic.sbr"
	-@erase "$(INTDIR)\monsters.obj"
	-@erase "$(INTDIR)\monsters.sbr"
	-@erase "$(INTDIR)\monsterstate.obj"
	-@erase "$(INTDIR)\monsterstate.sbr"
	-@erase "$(INTDIR)\mortar.obj"
	-@erase "$(INTDIR)\mortar.sbr"
	-@erase "$(INTDIR)\mp5.obj"
	-@erase "$(INTDIR)\mp5.sbr"
	-@erase "$(INTDIR)\multiplay_gamerules.obj"
	-@erase "$(INTDIR)\multiplay_gamerules.sbr"
	-@erase "$(INTDIR)\mustardgrenade.obj"
	-@erase "$(INTDIR)\mustardgrenade.sbr"
	-@erase "$(INTDIR)\narcogren.obj"
	-@erase "$(INTDIR)\narcogren.sbr"
	-@erase "$(INTDIR)\nervegrenade.obj"
	-@erase "$(INTDIR)\nervegrenade.sbr"
	-@erase "$(INTDIR)\nodes.obj"
	-@erase "$(INTDIR)\nodes.sbr"
	-@erase "$(INTDIR)\observer.obj"
	-@erase "$(INTDIR)\observer.sbr"
	-@erase "$(INTDIR)\p90.obj"
	-@erase "$(INTDIR)\p90.sbr"
	-@erase "$(INTDIR)\pathcorner.obj"
	-@erase "$(INTDIR)\pathcorner.sbr"
	-@erase "$(INTDIR)\plane.obj"
	-@erase "$(INTDIR)\plane.sbr"
	-@erase "$(INTDIR)\plats.obj"
	-@erase "$(INTDIR)\plats.sbr"
	-@erase "$(INTDIR)\player.obj"
	-@erase "$(INTDIR)\player.sbr"
	-@erase "$(INTDIR)\pm_debug.obj"
	-@erase "$(INTDIR)\pm_debug.sbr"
	-@erase "$(INTDIR)\pm_math.obj"
	-@erase "$(INTDIR)\pm_math.sbr"
	-@erase "$(INTDIR)\pm_shared.obj"
	-@erase "$(INTDIR)\pm_shared.sbr"
	-@erase "$(INTDIR)\psg1.obj"
	-@erase "$(INTDIR)\psg1.sbr"
	-@erase "$(INTDIR)\reetou.obj"
	-@erase "$(INTDIR)\reetou.sbr"
	-@erase "$(INTDIR)\replic_move.obj"
	-@erase "$(INTDIR)\replic_move.sbr"
	-@erase "$(INTDIR)\replicator.obj"
	-@erase "$(INTDIR)\replicator.sbr"
	-@erase "$(INTDIR)\rpg.obj"
	-@erase "$(INTDIR)\rpg.sbr"
	-@erase "$(INTDIR)\satchel.obj"
	-@erase "$(INTDIR)\satchel.sbr"
	-@erase "$(INTDIR)\schedule.obj"
	-@erase "$(INTDIR)\schedule.sbr"
	-@erase "$(INTDIR)\scripted.obj"
	-@erase "$(INTDIR)\scripted.sbr"
	-@erase "$(INTDIR)\sgtc_entities.obj"
	-@erase "$(INTDIR)\sgtc_entities.sbr"
	-@erase "$(INTDIR)\sgtc_replicateurs.obj"
	-@erase "$(INTDIR)\sgtc_replicateurs.sbr"
	-@erase "$(INTDIR)\shield.obj"
	-@erase "$(INTDIR)\shield.sbr"
	-@erase "$(INTDIR)\shotgun.obj"
	-@erase "$(INTDIR)\shotgun.sbr"
	-@erase "$(INTDIR)\singleplay_gamerules.obj"
	-@erase "$(INTDIR)\singleplay_gamerules.sbr"
	-@erase "$(INTDIR)\skill.obj"
	-@erase "$(INTDIR)\skill.sbr"
	-@erase "$(INTDIR)\smokenade.obj"
	-@erase "$(INTDIR)\smokenade.sbr"
	-@erase "$(INTDIR)\sound.obj"
	-@erase "$(INTDIR)\sound.sbr"
	-@erase "$(INTDIR)\soundent.obj"
	-@erase "$(INTDIR)\soundent.sbr"
	-@erase "$(INTDIR)\spectator.obj"
	-@erase "$(INTDIR)\spectator.sbr"
	-@erase "$(INTDIR)\squadmonster.obj"
	-@erase "$(INTDIR)\squadmonster.sbr"
	-@erase "$(INTDIR)\stargate_invisi.obj"
	-@erase "$(INTDIR)\stargate_invisi.sbr"
	-@erase "$(INTDIR)\stargate_replicateur.obj"
	-@erase "$(INTDIR)\stargate_replicateur.sbr"
	-@erase "$(INTDIR)\stargate_teamdm.obj"
	-@erase "$(INTDIR)\stargate_teamdm.sbr"
	-@erase "$(INTDIR)\stargate_unas.obj"
	-@erase "$(INTDIR)\stargate_unas.sbr"
	-@erase "$(INTDIR)\subs.obj"
	-@erase "$(INTDIR)\subs.sbr"
	-@erase "$(INTDIR)\tac.obj"
	-@erase "$(INTDIR)\tac.sbr"
	-@erase "$(INTDIR)\teamplay_gamerules.obj"
	-@erase "$(INTDIR)\teamplay_gamerules.sbr"
	-@erase "$(INTDIR)\token.obj"
	-@erase "$(INTDIR)\token.sbr"
	-@erase "$(INTDIR)\triggers.obj"
	-@erase "$(INTDIR)\triggers.sbr"
	-@erase "$(INTDIR)\tripmine.obj"
	-@erase "$(INTDIR)\tripmine.sbr"
	-@erase "$(INTDIR)\util.obj"
	-@erase "$(INTDIR)\util.sbr"
	-@erase "$(INTDIR)\vc60.idb"
	-@erase "$(INTDIR)\vc60.pdb"
	-@erase "$(INTDIR)\voice_gamemgr.obj"
	-@erase "$(INTDIR)\voice_gamemgr.sbr"
	-@erase "$(INTDIR)\weapons.obj"
	-@erase "$(INTDIR)\weapons.sbr"
	-@erase "$(INTDIR)\world.obj"
	-@erase "$(INTDIR)\world.sbr"
	-@erase "$(INTDIR)\zat.obj"
	-@erase "$(INTDIR)\zat.sbr"
	-@erase "$(INTDIR)\zatarc.obj"
	-@erase "$(INTDIR)\zatarc.sbr"
	-@erase "$(OUTDIR)\hl.bsc"
	-@erase "$(OUTDIR)\hl.dll"
	-@erase "$(OUTDIR)\hl.exp"
	-@erase "$(OUTDIR)\hl.lib"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

CPP=cl.exe
CPP_PROJ=/nologo /G5 /MT /W3 /Zi /O2 /I "..\dlls" /I "..\engine" /I "..\common" /I "..\pm_shared" /I "..\game_shared" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "QUIVER" /D "VOXEL" /D "QUAKE2" /D "VALVE_DLL" /D "CLIENT_WEAPONS" /Fr"$(INTDIR)\\" /Fp"$(INTDIR)\hl.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

.c{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.obj::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.c{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cpp{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

.cxx{$(INTDIR)}.sbr::
   $(CPP) @<<
   $(CPP_PROJ) $< 
<<

MTL=midl.exe
MTL_PROJ=/nologo /D "NDEBUG" /mktyplib203 /win32 
RSC=rc.exe
BSC32=bscmake.exe
BSC32_FLAGS=/nologo /o"$(OUTDIR)\hl.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\copyright1.sbr" \
	"$(INTDIR)\copyright10.sbr" \
	"$(INTDIR)\copyright11.sbr" \
	"$(INTDIR)\copyright12.sbr" \
	"$(INTDIR)\copyright13.sbr" \
	"$(INTDIR)\copyright14.sbr" \
	"$(INTDIR)\copyright15.sbr" \
	"$(INTDIR)\copyright16.sbr" \
	"$(INTDIR)\copyright17.sbr" \
	"$(INTDIR)\copyright18.sbr" \
	"$(INTDIR)\copyright19.sbr" \
	"$(INTDIR)\copyright2.sbr" \
	"$(INTDIR)\copyright20.sbr" \
	"$(INTDIR)\copyright21.sbr" \
	"$(INTDIR)\copyright22.sbr" \
	"$(INTDIR)\copyright23.sbr" \
	"$(INTDIR)\copyright24.sbr" \
	"$(INTDIR)\copyright25.sbr" \
	"$(INTDIR)\copyright26.sbr" \
	"$(INTDIR)\copyright27.sbr" \
	"$(INTDIR)\copyright28.sbr" \
	"$(INTDIR)\copyright29.sbr" \
	"$(INTDIR)\copyright3.sbr" \
	"$(INTDIR)\copyright30.sbr" \
	"$(INTDIR)\copyright31.sbr" \
	"$(INTDIR)\copyright32.sbr" \
	"$(INTDIR)\copyright33.sbr" \
	"$(INTDIR)\copyright34.sbr" \
	"$(INTDIR)\copyright35.sbr" \
	"$(INTDIR)\copyright36.sbr" \
	"$(INTDIR)\copyright37.sbr" \
	"$(INTDIR)\copyright38.sbr" \
	"$(INTDIR)\copyright39.sbr" \
	"$(INTDIR)\copyright4.sbr" \
	"$(INTDIR)\copyright40.sbr" \
	"$(INTDIR)\copyright41.sbr" \
	"$(INTDIR)\copyright42.sbr" \
	"$(INTDIR)\copyright43.sbr" \
	"$(INTDIR)\copyright44.sbr" \
	"$(INTDIR)\copyright45.sbr" \
	"$(INTDIR)\copyright46.sbr" \
	"$(INTDIR)\copyright47.sbr" \
	"$(INTDIR)\copyright48.sbr" \
	"$(INTDIR)\copyright49.sbr" \
	"$(INTDIR)\copyright5.sbr" \
	"$(INTDIR)\copyright6.sbr" \
	"$(INTDIR)\copyright7.sbr" \
	"$(INTDIR)\copyright8.sbr" \
	"$(INTDIR)\copyright9.sbr" \
	"$(INTDIR)\airtank.sbr" \
	"$(INTDIR)\animating.sbr" \
	"$(INTDIR)\animation.sbr" \
	"$(INTDIR)\batonsupplice.sbr" \
	"$(INTDIR)\bmodels.sbr" \
	"$(INTDIR)\buttons.sbr" \
	"$(INTDIR)\cbase.sbr" \
	"$(INTDIR)\client.sbr" \
	"$(INTDIR)\combat.sbr" \
	"$(INTDIR)\coujaf.sbr" \
	"$(INTDIR)\couteau.sbr" \
	"$(INTDIR)\defaultai.sbr" \
	"$(INTDIR)\deserteagle.sbr" \
	"$(INTDIR)\doors.sbr" \
	"$(INTDIR)\effects.sbr" \
	"$(INTDIR)\explode.sbr" \
	"$(INTDIR)\flashbang.sbr" \
	"$(INTDIR)\func_break.sbr" \
	"$(INTDIR)\func_tank.sbr" \
	"$(INTDIR)\gacgoa.sbr" \
	"$(INTDIR)\game.sbr" \
	"$(INTDIR)\gamerules.sbr" \
	"$(INTDIR)\ggrenade.sbr" \
	"$(INTDIR)\globals.sbr" \
	"$(INTDIR)\goaregen.sbr" \
	"$(INTDIR)\h_ai.sbr" \
	"$(INTDIR)\h_battery.sbr" \
	"$(INTDIR)\h_cycler.sbr" \
	"$(INTDIR)\h_export.sbr" \
	"$(INTDIR)\handgrenade.sbr" \
	"$(INTDIR)\healthkit.sbr" \
	"$(INTDIR)\hl_wpn_glock.sbr" \
	"$(INTDIR)\invis_weap.sbr" \
	"$(INTDIR)\items.sbr" \
	"$(INTDIR)\kamakazi.sbr" \
	"$(INTDIR)\lance.sbr" \
	"$(INTDIR)\larve.sbr" \
	"$(INTDIR)\lights.sbr" \
	"$(INTDIR)\m16.sbr" \
	"$(INTDIR)\maindieu.sbr" \
	"$(INTDIR)\maprules.sbr" \
	"$(INTDIR)\medic.sbr" \
	"$(INTDIR)\monsters.sbr" \
	"$(INTDIR)\monsterstate.sbr" \
	"$(INTDIR)\mortar.sbr" \
	"$(INTDIR)\mp5.sbr" \
	"$(INTDIR)\multiplay_gamerules.sbr" \
	"$(INTDIR)\mustardgrenade.sbr" \
	"$(INTDIR)\narcogren.sbr" \
	"$(INTDIR)\nervegrenade.sbr" \
	"$(INTDIR)\nodes.sbr" \
	"$(INTDIR)\observer.sbr" \
	"$(INTDIR)\p90.sbr" \
	"$(INTDIR)\pathcorner.sbr" \
	"$(INTDIR)\plane.sbr" \
	"$(INTDIR)\plats.sbr" \
	"$(INTDIR)\player.sbr" \
	"$(INTDIR)\pm_debug.sbr" \
	"$(INTDIR)\pm_math.sbr" \
	"$(INTDIR)\pm_shared.sbr" \
	"$(INTDIR)\psg1.sbr" \
	"$(INTDIR)\reetou.sbr" \
	"$(INTDIR)\replic_move.sbr" \
	"$(INTDIR)\replicator.sbr" \
	"$(INTDIR)\rpg.sbr" \
	"$(INTDIR)\satchel.sbr" \
	"$(INTDIR)\schedule.sbr" \
	"$(INTDIR)\scripted.sbr" \
	"$(INTDIR)\sgtc_entities.sbr" \
	"$(INTDIR)\sgtc_replicateurs.sbr" \
	"$(INTDIR)\shield.sbr" \
	"$(INTDIR)\shotgun.sbr" \
	"$(INTDIR)\singleplay_gamerules.sbr" \
	"$(INTDIR)\skill.sbr" \
	"$(INTDIR)\smokenade.sbr" \
	"$(INTDIR)\sound.sbr" \
	"$(INTDIR)\soundent.sbr" \
	"$(INTDIR)\spectator.sbr" \
	"$(INTDIR)\squadmonster.sbr" \
	"$(INTDIR)\stargate_invisi.sbr" \
	"$(INTDIR)\stargate_replicateur.sbr" \
	"$(INTDIR)\stargate_teamdm.sbr" \
	"$(INTDIR)\stargate_unas.sbr" \
	"$(INTDIR)\subs.sbr" \
	"$(INTDIR)\tac.sbr" \
	"$(INTDIR)\teamplay_gamerules.sbr" \
	"$(INTDIR)\token.sbr" \
	"$(INTDIR)\triggers.sbr" \
	"$(INTDIR)\tripmine.sbr" \
	"$(INTDIR)\util.sbr" \
	"$(INTDIR)\voice_gamemgr.sbr" \
	"$(INTDIR)\weapons.sbr" \
	"$(INTDIR)\world.sbr" \
	"$(INTDIR)\zat.sbr" \
	"$(INTDIR)\zatarc.sbr"

"$(OUTDIR)\hl.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib /nologo /subsystem:windows /dll /profile /debug /machine:I386 /def:".\hl.def" /out:"$(OUTDIR)\hl.dll" /implib:"$(OUTDIR)\hl.lib" 
LINK32_OBJS= \
	"$(INTDIR)\copyright1.obj" \
	"$(INTDIR)\copyright10.obj" \
	"$(INTDIR)\copyright11.obj" \
	"$(INTDIR)\copyright12.obj" \
	"$(INTDIR)\copyright13.obj" \
	"$(INTDIR)\copyright14.obj" \
	"$(INTDIR)\copyright15.obj" \
	"$(INTDIR)\copyright16.obj" \
	"$(INTDIR)\copyright17.obj" \
	"$(INTDIR)\copyright18.obj" \
	"$(INTDIR)\copyright19.obj" \
	"$(INTDIR)\copyright2.obj" \
	"$(INTDIR)\copyright20.obj" \
	"$(INTDIR)\copyright21.obj" \
	"$(INTDIR)\copyright22.obj" \
	"$(INTDIR)\copyright23.obj" \
	"$(INTDIR)\copyright24.obj" \
	"$(INTDIR)\copyright25.obj" \
	"$(INTDIR)\copyright26.obj" \
	"$(INTDIR)\copyright27.obj" \
	"$(INTDIR)\copyright28.obj" \
	"$(INTDIR)\copyright29.obj" \
	"$(INTDIR)\copyright3.obj" \
	"$(INTDIR)\copyright30.obj" \
	"$(INTDIR)\copyright31.obj" \
	"$(INTDIR)\copyright32.obj" \
	"$(INTDIR)\copyright33.obj" \
	"$(INTDIR)\copyright34.obj" \
	"$(INTDIR)\copyright35.obj" \
	"$(INTDIR)\copyright36.obj" \
	"$(INTDIR)\copyright37.obj" \
	"$(INTDIR)\copyright38.obj" \
	"$(INTDIR)\copyright39.obj" \
	"$(INTDIR)\copyright4.obj" \
	"$(INTDIR)\copyright40.obj" \
	"$(INTDIR)\copyright41.obj" \
	"$(INTDIR)\copyright42.obj" \
	"$(INTDIR)\copyright43.obj" \
	"$(INTDIR)\copyright44.obj" \
	"$(INTDIR)\copyright45.obj" \
	"$(INTDIR)\copyright46.obj" \
	"$(INTDIR)\copyright47.obj" \
	"$(INTDIR)\copyright48.obj" \
	"$(INTDIR)\copyright49.obj" \
	"$(INTDIR)\copyright5.obj" \
	"$(INTDIR)\copyright6.obj" \
	"$(INTDIR)\copyright7.obj" \
	"$(INTDIR)\copyright8.obj" \
	"$(INTDIR)\copyright9.obj" \
	"$(INTDIR)\airtank.obj" \
	"$(INTDIR)\animating.obj" \
	"$(INTDIR)\animation.obj" \
	"$(INTDIR)\batonsupplice.obj" \
	"$(INTDIR)\bmodels.obj" \
	"$(INTDIR)\buttons.obj" \
	"$(INTDIR)\cbase.obj" \
	"$(INTDIR)\client.obj" \
	"$(INTDIR)\combat.obj" \
	"$(INTDIR)\coujaf.obj" \
	"$(INTDIR)\couteau.obj" \
	"$(INTDIR)\defaultai.obj" \
	"$(INTDIR)\deserteagle.obj" \
	"$(INTDIR)\doors.obj" \
	"$(INTDIR)\effects.obj" \
	"$(INTDIR)\explode.obj" \
	"$(INTDIR)\flashbang.obj" \
	"$(INTDIR)\func_break.obj" \
	"$(INTDIR)\func_tank.obj" \
	"$(INTDIR)\gacgoa.obj" \
	"$(INTDIR)\game.obj" \
	"$(INTDIR)\gamerules.obj" \
	"$(INTDIR)\ggrenade.obj" \
	"$(INTDIR)\globals.obj" \
	"$(INTDIR)\goaregen.obj" \
	"$(INTDIR)\h_ai.obj" \
	"$(INTDIR)\h_battery.obj" \
	"$(INTDIR)\h_cycler.obj" \
	"$(INTDIR)\h_export.obj" \
	"$(INTDIR)\handgrenade.obj" \
	"$(INTDIR)\healthkit.obj" \
	"$(INTDIR)\hl_wpn_glock.obj" \
	"$(INTDIR)\invis_weap.obj" \
	"$(INTDIR)\items.obj" \
	"$(INTDIR)\kamakazi.obj" \
	"$(INTDIR)\lance.obj" \
	"$(INTDIR)\larve.obj" \
	"$(INTDIR)\lights.obj" \
	"$(INTDIR)\m16.obj" \
	"$(INTDIR)\maindieu.obj" \
	"$(INTDIR)\maprules.obj" \
	"$(INTDIR)\medic.obj" \
	"$(INTDIR)\monsters.obj" \
	"$(INTDIR)\monsterstate.obj" \
	"$(INTDIR)\mortar.obj" \
	"$(INTDIR)\mp5.obj" \
	"$(INTDIR)\multiplay_gamerules.obj" \
	"$(INTDIR)\mustardgrenade.obj" \
	"$(INTDIR)\narcogren.obj" \
	"$(INTDIR)\nervegrenade.obj" \
	"$(INTDIR)\nodes.obj" \
	"$(INTDIR)\observer.obj" \
	"$(INTDIR)\p90.obj" \
	"$(INTDIR)\pathcorner.obj" \
	"$(INTDIR)\plane.obj" \
	"$(INTDIR)\plats.obj" \
	"$(INTDIR)\player.obj" \
	"$(INTDIR)\pm_debug.obj" \
	"$(INTDIR)\pm_math.obj" \
	"$(INTDIR)\pm_shared.obj" \
	"$(INTDIR)\psg1.obj" \
	"$(INTDIR)\reetou.obj" \
	"$(INTDIR)\replic_move.obj" \
	"$(INTDIR)\replicator.obj" \
	"$(INTDIR)\rpg.obj" \
	"$(INTDIR)\satchel.obj" \
	"$(INTDIR)\schedule.obj" \
	"$(INTDIR)\scripted.obj" \
	"$(INTDIR)\sgtc_entities.obj" \
	"$(INTDIR)\sgtc_replicateurs.obj" \
	"$(INTDIR)\shield.obj" \
	"$(INTDIR)\shotgun.obj" \
	"$(INTDIR)\singleplay_gamerules.obj" \
	"$(INTDIR)\skill.obj" \
	"$(INTDIR)\smokenade.obj" \
	"$(INTDIR)\sound.obj" \
	"$(INTDIR)\soundent.obj" \
	"$(INTDIR)\spectator.obj" \
	"$(INTDIR)\squadmonster.obj" \
	"$(INTDIR)\stargate_invisi.obj" \
	"$(INTDIR)\stargate_replicateur.obj" \
	"$(INTDIR)\stargate_teamdm.obj" \
	"$(INTDIR)\stargate_unas.obj" \
	"$(INTDIR)\subs.obj" \
	"$(INTDIR)\tac.obj" \
	"$(INTDIR)\teamplay_gamerules.obj" \
	"$(INTDIR)\token.obj" \
	"$(INTDIR)\triggers.obj" \
	"$(INTDIR)\tripmine.obj" \
	"$(INTDIR)\util.obj" \
	"$(INTDIR)\voice_gamemgr.obj" \
	"$(INTDIR)\weapons.obj" \
	"$(INTDIR)\world.obj" \
	"$(INTDIR)\zat.obj" \
	"$(INTDIR)\zatarc.obj"

"$(OUTDIR)\hl.dll" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 


!IF "$(NO_EXTERNAL_DEPS)" != "1"
!IF EXISTS("hl.dep")
!INCLUDE "hl.dep"
!ELSE 
!MESSAGE Warning: cannot find "hl.dep"
!ENDIF 
!ENDIF 


!IF "$(CFG)" == "hl - Win32 Release" || "$(CFG)" == "hl - Win32 Debug" || "$(CFG)" == "hl - Win32 Profile"
SOURCE=.\copy\copyright1.cpp

"$(INTDIR)\copyright1.obj"	"$(INTDIR)\copyright1.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright10.cpp

"$(INTDIR)\copyright10.obj"	"$(INTDIR)\copyright10.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright11.cpp

"$(INTDIR)\copyright11.obj"	"$(INTDIR)\copyright11.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright12.cpp

"$(INTDIR)\copyright12.obj"	"$(INTDIR)\copyright12.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright13.cpp

"$(INTDIR)\copyright13.obj"	"$(INTDIR)\copyright13.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright14.cpp

"$(INTDIR)\copyright14.obj"	"$(INTDIR)\copyright14.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright15.cpp

"$(INTDIR)\copyright15.obj"	"$(INTDIR)\copyright15.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright16.cpp

"$(INTDIR)\copyright16.obj"	"$(INTDIR)\copyright16.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright17.cpp

"$(INTDIR)\copyright17.obj"	"$(INTDIR)\copyright17.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright18.cpp

"$(INTDIR)\copyright18.obj"	"$(INTDIR)\copyright18.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright19.cpp

"$(INTDIR)\copyright19.obj"	"$(INTDIR)\copyright19.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright2.cpp

"$(INTDIR)\copyright2.obj"	"$(INTDIR)\copyright2.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright20.cpp

"$(INTDIR)\copyright20.obj"	"$(INTDIR)\copyright20.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright21.cpp

"$(INTDIR)\copyright21.obj"	"$(INTDIR)\copyright21.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright22.cpp

"$(INTDIR)\copyright22.obj"	"$(INTDIR)\copyright22.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright23.cpp

"$(INTDIR)\copyright23.obj"	"$(INTDIR)\copyright23.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright24.cpp

"$(INTDIR)\copyright24.obj"	"$(INTDIR)\copyright24.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright25.cpp

"$(INTDIR)\copyright25.obj"	"$(INTDIR)\copyright25.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright26.cpp

"$(INTDIR)\copyright26.obj"	"$(INTDIR)\copyright26.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright27.cpp

"$(INTDIR)\copyright27.obj"	"$(INTDIR)\copyright27.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright28.cpp

"$(INTDIR)\copyright28.obj"	"$(INTDIR)\copyright28.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright29.cpp

"$(INTDIR)\copyright29.obj"	"$(INTDIR)\copyright29.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright3.cpp

"$(INTDIR)\copyright3.obj"	"$(INTDIR)\copyright3.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright30.cpp

"$(INTDIR)\copyright30.obj"	"$(INTDIR)\copyright30.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright31.cpp

"$(INTDIR)\copyright31.obj"	"$(INTDIR)\copyright31.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright32.cpp

"$(INTDIR)\copyright32.obj"	"$(INTDIR)\copyright32.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright33.cpp

"$(INTDIR)\copyright33.obj"	"$(INTDIR)\copyright33.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright34.cpp

"$(INTDIR)\copyright34.obj"	"$(INTDIR)\copyright34.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright35.cpp

"$(INTDIR)\copyright35.obj"	"$(INTDIR)\copyright35.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright36.cpp

"$(INTDIR)\copyright36.obj"	"$(INTDIR)\copyright36.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright37.cpp

"$(INTDIR)\copyright37.obj"	"$(INTDIR)\copyright37.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright38.cpp

"$(INTDIR)\copyright38.obj"	"$(INTDIR)\copyright38.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright39.cpp

"$(INTDIR)\copyright39.obj"	"$(INTDIR)\copyright39.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright4.cpp

"$(INTDIR)\copyright4.obj"	"$(INTDIR)\copyright4.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright40.cpp

"$(INTDIR)\copyright40.obj"	"$(INTDIR)\copyright40.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright41.cpp

"$(INTDIR)\copyright41.obj"	"$(INTDIR)\copyright41.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright42.cpp

"$(INTDIR)\copyright42.obj"	"$(INTDIR)\copyright42.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright43.cpp

"$(INTDIR)\copyright43.obj"	"$(INTDIR)\copyright43.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright44.cpp

"$(INTDIR)\copyright44.obj"	"$(INTDIR)\copyright44.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright45.cpp

"$(INTDIR)\copyright45.obj"	"$(INTDIR)\copyright45.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright46.cpp

"$(INTDIR)\copyright46.obj"	"$(INTDIR)\copyright46.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright47.cpp

"$(INTDIR)\copyright47.obj"	"$(INTDIR)\copyright47.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright48.cpp

"$(INTDIR)\copyright48.obj"	"$(INTDIR)\copyright48.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright49.cpp

"$(INTDIR)\copyright49.obj"	"$(INTDIR)\copyright49.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright5.cpp

"$(INTDIR)\copyright5.obj"	"$(INTDIR)\copyright5.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright6.cpp

"$(INTDIR)\copyright6.obj"	"$(INTDIR)\copyright6.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright7.cpp

"$(INTDIR)\copyright7.obj"	"$(INTDIR)\copyright7.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright8.cpp

"$(INTDIR)\copyright8.obj"	"$(INTDIR)\copyright8.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\copy\copyright9.cpp

"$(INTDIR)\copyright9.obj"	"$(INTDIR)\copyright9.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\aflock.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\aflock.obj"	"$(INTDIR)\aflock.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\aflock.obj"	"$(INTDIR)\aflock.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\agrunt.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\agrunt.obj"	"$(INTDIR)\agrunt.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\agrunt.obj"	"$(INTDIR)\agrunt.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\airtank.cpp

"$(INTDIR)\airtank.obj"	"$(INTDIR)\airtank.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\animating.cpp

"$(INTDIR)\animating.obj"	"$(INTDIR)\animating.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\animation.cpp

"$(INTDIR)\animation.obj"	"$(INTDIR)\animation.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\apache.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\apache.obj"	"$(INTDIR)\apache.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\apache.obj"	"$(INTDIR)\apache.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\barnacle.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\barnacle.obj"	"$(INTDIR)\barnacle.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\barnacle.obj"	"$(INTDIR)\barnacle.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\barney.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\barney.obj"	"$(INTDIR)\barney.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\barney.obj"	"$(INTDIR)\barney.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\batonsupplice.cpp

"$(INTDIR)\batonsupplice.obj"	"$(INTDIR)\batonsupplice.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\bigmomma.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\bigmomma.obj"	"$(INTDIR)\bigmomma.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\bigmomma.obj"	"$(INTDIR)\bigmomma.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\bloater.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\bloater.obj"	"$(INTDIR)\bloater.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\bloater.obj"	"$(INTDIR)\bloater.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\bmodels.cpp

"$(INTDIR)\bmodels.obj"	"$(INTDIR)\bmodels.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\bullsquid.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\bullsquid.obj"	"$(INTDIR)\bullsquid.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\bullsquid.obj"	"$(INTDIR)\bullsquid.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\buttons.cpp

"$(INTDIR)\buttons.obj"	"$(INTDIR)\buttons.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\cbase.cpp

"$(INTDIR)\cbase.obj"	"$(INTDIR)\cbase.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\client.cpp

"$(INTDIR)\client.obj"	"$(INTDIR)\client.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\combat.cpp

"$(INTDIR)\combat.obj"	"$(INTDIR)\combat.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\controller.cpp

!IF  "$(CFG)" == "hl - Win32 Release"

CPP_SWITCHES=/nologo /G5 /MT /W3 /Zi /O2 /I "..\dlls" /I "..\engine" /I "..\common" /I "..\pm_shared" /I "..\game_shared" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "QUIVER" /D "VOXEL" /D "QUAKE2" /D "VALVE_DLL" /D "CLIENT_WEAPONS" /Fr"$(INTDIR)\\" /Fp"$(INTDIR)\hl.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\controller.obj"	"$(INTDIR)\controller.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"

CPP_SWITCHES=/nologo /G5 /MTd /W3 /Gm /ZI /Od /I "..\dlls" /I "..\engine" /I "..\common" /I "..\game_shared" /I "..\pm_shared" /I "..\\" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /D "QUIVER" /D "VOXEL" /D "QUAKE2" /D "VALVE_DLL" /D "CLIENT_WEAPONS" /FR"$(INTDIR)\\" /Fp"$(INTDIR)\hl.pch" /YX /Fo"$(INTDIR)\\" /Fd"$(INTDIR)\\" /FD /c 

"$(INTDIR)\controller.obj"	"$(INTDIR)\controller.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) @<<
  $(CPP_SWITCHES) $(SOURCE)
<<


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\coujaf.cpp

"$(INTDIR)\coujaf.obj"	"$(INTDIR)\coujaf.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\couteau.cpp

"$(INTDIR)\couteau.obj"	"$(INTDIR)\couteau.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\defaultai.cpp

"$(INTDIR)\defaultai.obj"	"$(INTDIR)\defaultai.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\deserteagle.cpp

"$(INTDIR)\deserteagle.obj"	"$(INTDIR)\deserteagle.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\doors.cpp

"$(INTDIR)\doors.obj"	"$(INTDIR)\doors.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\effects.cpp

"$(INTDIR)\effects.obj"	"$(INTDIR)\effects.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\egon.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\egon.obj"	"$(INTDIR)\egon.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\egon.obj"	"$(INTDIR)\egon.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\explode.cpp

"$(INTDIR)\explode.obj"	"$(INTDIR)\explode.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\flashbang.cpp

"$(INTDIR)\flashbang.obj"	"$(INTDIR)\flashbang.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\flyingmonster.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\flyingmonster.obj"	"$(INTDIR)\flyingmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\flyingmonster.obj"	"$(INTDIR)\flyingmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\func_break.cpp

"$(INTDIR)\func_break.obj"	"$(INTDIR)\func_break.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\func_tank.cpp

"$(INTDIR)\func_tank.obj"	"$(INTDIR)\func_tank.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\gacgoa.cpp

"$(INTDIR)\gacgoa.obj"	"$(INTDIR)\gacgoa.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\game.cpp

"$(INTDIR)\game.obj"	"$(INTDIR)\game.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\gamerules.cpp

"$(INTDIR)\gamerules.obj"	"$(INTDIR)\gamerules.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\gargantua.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\gargantua.obj"	"$(INTDIR)\gargantua.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\gargantua.obj"	"$(INTDIR)\gargantua.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\genericmonster.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\genericmonster.obj"	"$(INTDIR)\genericmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\genericmonster.obj"	"$(INTDIR)\genericmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\ggrenade.cpp

"$(INTDIR)\ggrenade.obj"	"$(INTDIR)\ggrenade.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\globals.cpp

"$(INTDIR)\globals.obj"	"$(INTDIR)\globals.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\gman.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\gman.obj"	"$(INTDIR)\gman.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\gman.obj"	"$(INTDIR)\gman.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\goaregen.cpp

"$(INTDIR)\goaregen.obj"	"$(INTDIR)\goaregen.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\h_ai.cpp

"$(INTDIR)\h_ai.obj"	"$(INTDIR)\h_ai.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\h_battery.cpp

"$(INTDIR)\h_battery.obj"	"$(INTDIR)\h_battery.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\h_cine.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\h_cine.obj"	"$(INTDIR)\h_cine.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\h_cine.obj"	"$(INTDIR)\h_cine.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\h_cycler.cpp

"$(INTDIR)\h_cycler.obj"	"$(INTDIR)\h_cycler.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\h_export.cpp

"$(INTDIR)\h_export.obj"	"$(INTDIR)\h_export.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\handgrenade.cpp

"$(INTDIR)\handgrenade.obj"	"$(INTDIR)\handgrenade.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\hassassin.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\hassassin.obj"	"$(INTDIR)\hassassin.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\hassassin.obj"	"$(INTDIR)\hassassin.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\headcrab.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\headcrab.obj"	"$(INTDIR)\headcrab.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\headcrab.obj"	"$(INTDIR)\headcrab.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\healthkit.cpp

"$(INTDIR)\healthkit.obj"	"$(INTDIR)\healthkit.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\hgrunt.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\hgrunt.obj"	"$(INTDIR)\hgrunt.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\hgrunt.obj"	"$(INTDIR)\hgrunt.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\wpn_shared\hl_wpn_glock.cpp

"$(INTDIR)\hl_wpn_glock.obj"	"$(INTDIR)\hl_wpn_glock.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\hornet.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\hornet.obj"	"$(INTDIR)\hornet.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\hornet.obj"	"$(INTDIR)\hornet.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\houndeye.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\houndeye.obj"	"$(INTDIR)\houndeye.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\houndeye.obj"	"$(INTDIR)\houndeye.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\ichthyosaur.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\ichthyosaur.obj"	"$(INTDIR)\ichthyosaur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\ichthyosaur.obj"	"$(INTDIR)\ichthyosaur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\invis_weap.cpp

"$(INTDIR)\invis_weap.obj"	"$(INTDIR)\invis_weap.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\islave.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\islave.obj"	"$(INTDIR)\islave.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\islave.obj"	"$(INTDIR)\islave.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\items.cpp

"$(INTDIR)\items.obj"	"$(INTDIR)\items.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\kamakazi.cpp

"$(INTDIR)\kamakazi.obj"	"$(INTDIR)\kamakazi.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\lance.cpp

"$(INTDIR)\lance.obj"	"$(INTDIR)\lance.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\larve.cpp

"$(INTDIR)\larve.obj"	"$(INTDIR)\larve.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\leech.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\leech.obj"	"$(INTDIR)\leech.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\leech.obj"	"$(INTDIR)\leech.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\lights.cpp

"$(INTDIR)\lights.obj"	"$(INTDIR)\lights.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\m16.cpp

"$(INTDIR)\m16.obj"	"$(INTDIR)\m16.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\maindieu.cpp

"$(INTDIR)\maindieu.obj"	"$(INTDIR)\maindieu.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\maprules.cpp

"$(INTDIR)\maprules.obj"	"$(INTDIR)\maprules.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\medic.cpp

"$(INTDIR)\medic.obj"	"$(INTDIR)\medic.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\monstermaker.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\monstermaker.obj"	"$(INTDIR)\monstermaker.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\monstermaker.obj"	"$(INTDIR)\monstermaker.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\monsters.cpp

"$(INTDIR)\monsters.obj"	"$(INTDIR)\monsters.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\monsterstate.cpp

"$(INTDIR)\monsterstate.obj"	"$(INTDIR)\monsterstate.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\mortar.cpp

"$(INTDIR)\mortar.obj"	"$(INTDIR)\mortar.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\mp5.cpp

"$(INTDIR)\mp5.obj"	"$(INTDIR)\mp5.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\multiplay_gamerules.cpp

"$(INTDIR)\multiplay_gamerules.obj"	"$(INTDIR)\multiplay_gamerules.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\mustardgrenade.cpp

"$(INTDIR)\mustardgrenade.obj"	"$(INTDIR)\mustardgrenade.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\narcogren.cpp

"$(INTDIR)\narcogren.obj"	"$(INTDIR)\narcogren.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\nervegrenade.cpp

"$(INTDIR)\nervegrenade.obj"	"$(INTDIR)\nervegrenade.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\nihilanth.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\nihilanth.obj"	"$(INTDIR)\nihilanth.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\nihilanth.obj"	"$(INTDIR)\nihilanth.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\nodes.cpp

"$(INTDIR)\nodes.obj"	"$(INTDIR)\nodes.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\observer.cpp

"$(INTDIR)\observer.obj"	"$(INTDIR)\observer.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\osprey.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\osprey.obj"	"$(INTDIR)\osprey.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\osprey.obj"	"$(INTDIR)\osprey.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\p90.cpp

"$(INTDIR)\p90.obj"	"$(INTDIR)\p90.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\pathcorner.cpp

"$(INTDIR)\pathcorner.obj"	"$(INTDIR)\pathcorner.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\plane.cpp

"$(INTDIR)\plane.obj"	"$(INTDIR)\plane.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\plats.cpp

"$(INTDIR)\plats.obj"	"$(INTDIR)\plats.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\player.cpp

"$(INTDIR)\player.obj"	"$(INTDIR)\player.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=..\pm_shared\pm_debug.c

"$(INTDIR)\pm_debug.obj"	"$(INTDIR)\pm_debug.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=..\pm_shared\pm_math.c

"$(INTDIR)\pm_math.obj"	"$(INTDIR)\pm_math.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=..\pm_shared\pm_shared.c

"$(INTDIR)\pm_shared.obj"	"$(INTDIR)\pm_shared.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\psg1.cpp

"$(INTDIR)\psg1.obj"	"$(INTDIR)\psg1.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\rat.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\rat.obj"	"$(INTDIR)\rat.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\rat.obj"	"$(INTDIR)\rat.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\reetou.cpp

"$(INTDIR)\reetou.obj"	"$(INTDIR)\reetou.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\replic_move.cpp

"$(INTDIR)\replic_move.obj"	"$(INTDIR)\replic_move.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\replic_weapon.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\replic_weapon.obj"	"$(INTDIR)\replic_weapon.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\replic_weapon.obj"	"$(INTDIR)\replic_weapon.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\replicateur.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\replicateur.obj"	"$(INTDIR)\replicateur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\replicateur.obj"	"$(INTDIR)\replicateur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\replicator.cpp

"$(INTDIR)\replicator.obj"	"$(INTDIR)\replicator.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\roach.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\roach.obj"	"$(INTDIR)\roach.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\roach.obj"	"$(INTDIR)\roach.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\rpg.cpp

"$(INTDIR)\rpg.obj"	"$(INTDIR)\rpg.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\satchel.cpp

"$(INTDIR)\satchel.obj"	"$(INTDIR)\satchel.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\schedule.cpp

"$(INTDIR)\schedule.obj"	"$(INTDIR)\schedule.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\scientist.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\scientist.obj"	"$(INTDIR)\scientist.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\scientist.obj"	"$(INTDIR)\scientist.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\scripted.cpp

"$(INTDIR)\scripted.obj"	"$(INTDIR)\scripted.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\sgtc_entities.cpp

"$(INTDIR)\sgtc_entities.obj"	"$(INTDIR)\sgtc_entities.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\sgtc_replicateurs.cpp

"$(INTDIR)\sgtc_replicateurs.obj"	"$(INTDIR)\sgtc_replicateurs.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\shield.cpp

"$(INTDIR)\shield.obj"	"$(INTDIR)\shield.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\shotgun.cpp

"$(INTDIR)\shotgun.obj"	"$(INTDIR)\shotgun.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\singleplay_gamerules.cpp

"$(INTDIR)\singleplay_gamerules.obj"	"$(INTDIR)\singleplay_gamerules.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\skill.cpp

"$(INTDIR)\skill.obj"	"$(INTDIR)\skill.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\smokenade.cpp

"$(INTDIR)\smokenade.obj"	"$(INTDIR)\smokenade.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\sound.cpp

"$(INTDIR)\sound.obj"	"$(INTDIR)\sound.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\soundent.cpp

"$(INTDIR)\soundent.obj"	"$(INTDIR)\soundent.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\spectateur.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\spectateur.obj"	"$(INTDIR)\spectateur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\spectateur.obj"	"$(INTDIR)\spectateur.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\spectator.cpp

"$(INTDIR)\spectator.obj"	"$(INTDIR)\spectator.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\squadmonster.cpp

"$(INTDIR)\squadmonster.obj"	"$(INTDIR)\squadmonster.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\stargate_invisi.cpp

"$(INTDIR)\stargate_invisi.obj"	"$(INTDIR)\stargate_invisi.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\stargate_replic.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\stargate_replic.obj"	"$(INTDIR)\stargate_replic.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\stargate_replic.obj"	"$(INTDIR)\stargate_replic.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\stargate_replicateur.cpp

"$(INTDIR)\stargate_replicateur.obj"	"$(INTDIR)\stargate_replicateur.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\stargate_teamdm.cpp

"$(INTDIR)\stargate_teamdm.obj"	"$(INTDIR)\stargate_teamdm.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\stargate_unas.cpp

"$(INTDIR)\stargate_unas.obj"	"$(INTDIR)\stargate_unas.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\subs.cpp

"$(INTDIR)\subs.obj"	"$(INTDIR)\subs.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\tac.cpp

"$(INTDIR)\tac.obj"	"$(INTDIR)\tac.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\talkmonster.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\talkmonster.obj"	"$(INTDIR)\talkmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\talkmonster.obj"	"$(INTDIR)\talkmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\teamplay_gamerules.cpp

"$(INTDIR)\teamplay_gamerules.obj"	"$(INTDIR)\teamplay_gamerules.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\tempmonster.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\tempmonster.obj"	"$(INTDIR)\tempmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\tempmonster.obj"	"$(INTDIR)\tempmonster.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\tentacle.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\tentacle.obj"	"$(INTDIR)\tentacle.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\tentacle.obj"	"$(INTDIR)\tentacle.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\token.cpp

"$(INTDIR)\token.obj"	"$(INTDIR)\token.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\triggers.cpp

"$(INTDIR)\triggers.obj"	"$(INTDIR)\triggers.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\tripmine.cpp

"$(INTDIR)\tripmine.obj"	"$(INTDIR)\tripmine.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\turret.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\turret.obj"	"$(INTDIR)\turret.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\turret.obj"	"$(INTDIR)\turret.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\util.cpp

"$(INTDIR)\util.obj"	"$(INTDIR)\util.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=..\game_shared\voice_gamemgr.cpp

"$(INTDIR)\voice_gamemgr.obj"	"$(INTDIR)\voice_gamemgr.sbr" : $(SOURCE) "$(INTDIR)"
	$(CPP) $(CPP_PROJ) $(SOURCE)


SOURCE=.\weapons.cpp

"$(INTDIR)\weapons.obj"	"$(INTDIR)\weapons.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\world.cpp

"$(INTDIR)\world.obj"	"$(INTDIR)\world.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\xen.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\xen.obj"	"$(INTDIR)\xen.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\xen.obj"	"$(INTDIR)\xen.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 

SOURCE=.\zat.cpp

"$(INTDIR)\zat.obj"	"$(INTDIR)\zat.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\zatarc.cpp

"$(INTDIR)\zatarc.obj"	"$(INTDIR)\zatarc.sbr" : $(SOURCE) "$(INTDIR)"


SOURCE=.\zombie.cpp

!IF  "$(CFG)" == "hl - Win32 Release"


"$(INTDIR)\zombie.obj"	"$(INTDIR)\zombie.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Debug"


"$(INTDIR)\zombie.obj"	"$(INTDIR)\zombie.sbr" : $(SOURCE) "$(INTDIR)"


!ELSEIF  "$(CFG)" == "hl - Win32 Profile"

!ENDIF 


!ENDIF 

