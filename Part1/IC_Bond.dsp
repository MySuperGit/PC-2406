# Microsoft Developer Studio Project File - Name="IC_Bond" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=IC_Bond - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "IC_Bond.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "IC_Bond.mak" CFG="IC_Bond - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "IC_Bond - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "IC_Bond - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "IC_Bond - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "NDEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy release\*.exe ..\Bt_bin  /y
# End Special Build Tool

!ELSEIF  "$(CFG)" == "IC_Bond - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /Yu"stdafx.h" /FD /GZ /c
# ADD CPP /nologo /MDd /W3 /Gm /GX /ZI /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "_AFXDLL" /D "_MBCS" /FR /Yu"stdafx.h" /FD /GZ /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x804 /d "_DEBUG" /d "_AFXDLL"
# ADD RSC /l 0x804 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# Begin Special Build Tool
SOURCE="$(InputPath)"
PostBuild_Cmds=copy debug\*.exe ..\Bt_bin  /y
# End Special Build Tool

!ENDIF 

# Begin Target

# Name "IC_Bond - Win32 Release"
# Name "IC_Bond - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\AutoBond.cpp
# End Source File
# Begin Source File

SOURCE=.\ButtonEx.cpp
# End Source File
# Begin Source File

SOURCE=.\CamView.cpp
# End Source File
# Begin Source File

SOURCE=.\ControlPanel.cpp
# End Source File
# Begin Source File

SOURCE=.\CXListCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\DialogBaseEx.cpp
# End Source File
# Begin Source File

SOURCE=.\DialogBasEx.cpp
# End Source File
# Begin Source File

SOURCE=.\DialogBasExt.cpp
# End Source File
# Begin Source File

SOURCE=.\DialogKeybd.cpp
# End Source File
# Begin Source File

SOURCE=.\DialogKeybdT.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgAutoBond.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgCCdInsPect.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgDieWh.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgEpWh.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgFileprg.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainBondWnd.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiBond.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiDiag.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiHomeMtr.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiLog.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUIPara.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiPrg.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiSys.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMoveOp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMsgBox.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMsgBox2.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgMtrDiagBase.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgPrgName.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSaveAs.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysDBA.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysDBZ.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysDelay.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysEJP.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysEPZ.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysSet.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysSOL.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgSysTime.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgTestRun.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiBdStep.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrComm.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrDlgPK.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrEP2T.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrIO.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrJmp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrSpan.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiJogMvTo.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUIMtrIOPwm.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiMtrJogMv.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaEpXy.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaJump.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaOther.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUIParaPick.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaSaiPan.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt1.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt2.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt3.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt4.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgWf1.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysCcdCali.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysDlgDBA.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysEp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysJmp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptPosSet.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptPosSet2.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptSet2.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysPick.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysSp.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgUiWhJogMv.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWaferSet.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWfCali.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWfDieDist.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWfDiePTSet.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWfDieTeach.cpp
# End Source File
# Begin Source File

SOURCE=.\DlgWfRange.cpp
# End Source File
# Begin Source File

SOURCE=.\HeaderCtrlCl.cpp
# End Source File
# Begin Source File

SOURCE=.\IC_Bond.cpp
# End Source File
# Begin Source File

SOURCE=.\IC_Bond.rc
# End Source File
# Begin Source File

SOURCE=.\IC_BondDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\IC_BondView.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\MyDialogBar.cpp
# End Source File
# Begin Source File

SOURCE=.\MySplitterWnd.cpp
# End Source File
# Begin Source File

SOURCE=.\MyTabCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\RepBtn.cpp
# End Source File
# Begin Source File

SOURCE=.\RepBtn1.cpp
# End Source File
# Begin Source File

SOURCE=.\RepBtn1.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\ButtonEx.h
# End Source File
# Begin Source File

SOURCE=.\CamView.h
# End Source File
# Begin Source File

SOURCE=.\ControlPanel.h
# End Source File
# Begin Source File

SOURCE=.\CXListCtrl.h
# End Source File
# Begin Source File

SOURCE=.\DialogBaseEx.h
# End Source File
# Begin Source File

SOURCE=.\DialogBasEx.h
# End Source File
# Begin Source File

SOURCE=.\DialogBasExt.h
# End Source File
# Begin Source File

SOURCE=.\DialogKeybd.h
# End Source File
# Begin Source File

SOURCE=.\DialogKeybdT.h
# End Source File
# Begin Source File

SOURCE=.\DlgAutoBond.h
# End Source File
# Begin Source File

SOURCE=.\DlgCCdInsPect.h
# End Source File
# Begin Source File

SOURCE=.\DlgDieWh.h
# End Source File
# Begin Source File

SOURCE=.\DlgEpWh.h
# End Source File
# Begin Source File

SOURCE=.\DlgFileprg.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainBondWnd.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiBond.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiDiag.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiHomeMtr.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiLog.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUIPara.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiPrg.h
# End Source File
# Begin Source File

SOURCE=.\DlgMainUiSys.h
# End Source File
# Begin Source File

SOURCE=.\DlgMoveOp.h
# End Source File
# Begin Source File

SOURCE=.\DlgMsgBox.h
# End Source File
# Begin Source File

SOURCE=.\DlgMsgBox2.h
# End Source File
# Begin Source File

SOURCE=.\DlgMtrDiagBase.h
# End Source File
# Begin Source File

SOURCE=.\DlgPrgName.h
# End Source File
# Begin Source File

SOURCE=.\DlgSaveAs.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysDBA.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysDBZ.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysDelay.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysEJP.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysEPZ.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysSet.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysSOL.h
# End Source File
# Begin Source File

SOURCE=.\DlgSysTime.h
# End Source File
# Begin Source File

SOURCE=.\DlgTestRun.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiBdStep.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrComm.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrEP2T.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrIO.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrJmp.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiDiagMtrSpan.h
# End Source File
# Begin Source File

SOURCE=.\DlgUIMtrIOPwm.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaEpXy.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaJump.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaOther.h
# End Source File
# Begin Source File

SOURCE=.\DlgUIParaPick.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiParaSaiPan.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt1.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt2.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt3.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgEdt4.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiPrgWf1.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysDlgDBA.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysEp.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysJmp.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptPosSet.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptPosSet2.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysOptSet2.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysPick.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiSysSp.h
# End Source File
# Begin Source File

SOURCE=.\DlgUiWhJogMv.h
# End Source File
# Begin Source File

SOURCE=.\DlgWaferSet.h
# End Source File
# Begin Source File

SOURCE=.\DlgWfCali.h
# End Source File
# Begin Source File

SOURCE=.\DlgWfDieDist.h
# End Source File
# Begin Source File

SOURCE=.\DlgWfDiePTSet.h
# End Source File
# Begin Source File

SOURCE=.\DlgWfDieTeach.h
# End Source File
# Begin Source File

SOURCE=.\DlgWfRange.h
# End Source File
# Begin Source File

SOURCE=.\HeaderCtrlCl.h
# End Source File
# Begin Source File

SOURCE=.\IC_Bond.h
# End Source File
# Begin Source File

SOURCE=.\IC_BondDoc.h
# End Source File
# Begin Source File

SOURCE=.\IC_BondView.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\MyDialogBar.h
# End Source File
# Begin Source File

SOURCE=.\MySpliterWnd.h
# End Source File
# Begin Source File

SOURCE=.\MyTabCtrl.h
# End Source File
# Begin Source File

SOURCE=.\RepBtn.h
# End Source File
# Begin Source File

SOURCE=.\Resource.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\Button1.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Button2.bmp
# End Source File
# Begin Source File

SOURCE=.\res\Button3.bmp
# End Source File
# Begin Source File

SOURCE=.\res\button_down.bmp
# End Source File
# Begin Source File

SOURCE=.\res\button_hot.bmp
# End Source File
# Begin Source File

SOURCE=.\res\button_normal.bmp
# End Source File
# Begin Source File

SOURCE=.\res\IC_Bond.ico
# End Source File
# Begin Source File

SOURCE=.\res\IC_Bond.rc2
# End Source File
# Begin Source File

SOURCE=.\res\IC_BondDoc.ico
# End Source File
# Begin Source File

SOURCE=.\res\Toolbar.bmp
# End Source File
# End Group
# Begin Group "Run"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Algthms.cpp
# End Source File
# Begin Source File

SOURCE=.\Algthms.h
# End Source File
# Begin Source File

SOURCE=.\CIniRead.cpp
# End Source File
# Begin Source File

SOURCE=.\CIniRead.h
# End Source File
# Begin Source File

SOURCE=.\g_Func.cpp
# End Source File
# Begin Source File

SOURCE=.\g_Func.h
# End Source File
# Begin Source File

SOURCE=.\MachineData.cpp
# End Source File
# Begin Source File

SOURCE=.\MachineData.h
# End Source File
# End Group
# Begin Group "ImagShow"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\Graph.cpp
# End Source File
# Begin Source File

SOURCE=.\Graph.h
# End Source File
# End Group
# Begin Group "hmi"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\hmi\IoCheckButton.cpp
# End Source File
# Begin Source File

SOURCE=.\hmi\IoCheckButton.h
# End Source File
# Begin Source File

SOURCE=.\hmi\IoLedStatic.cpp
# End Source File
# Begin Source File

SOURCE=.\hmi\IoLedStatic.h
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorBtn.cpp
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorBtn.h
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorSmartEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorSmartEdit.h
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorSpin.cpp
# End Source File
# Begin Source File

SOURCE=.\hmi\MyColorSpin.h
# End Source File
# End Group
# Begin Group "Module"

# PROP Default_Filter ""
# Begin Group "gui"

# PROP Default_Filter ""
# Begin Group "SmartEdit"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\MODULE\gui\SmartEdit\Sliders.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\SmartEdit\Sliders.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\SmartEdit\SmartEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\SmartEdit\SmartEdit.h
# End Source File
# End Group
# Begin Group "QBufferDc"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\MODULE\gui\QBufferDc\QBufferDC.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\QBufferDc\QBufferDC.h
# End Source File
# End Group
# Begin Group "EnTabCtrl"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\MODULE\gui\EnTabCtrl\BaseTabCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\EnTabCtrl\BaseTabCtrl.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\EnTabCtrl\EnTabCtrl.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\EnTabCtrl\EnTabCtrl.h
# End Source File
# End Group
# Begin Group "ColoredCombo"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredCombo.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredCombo.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredEdit.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredEditInCombo.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ColoredCombo\ColoredEditInCombo.h
# End Source File
# End Group
# Begin Group "ButtonSt"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\BCMenu.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\BCMenu.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\BtnST.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\BtnST.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\CeXDib.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\CeXDib.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\ShadeButtonST.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\ShadeButtonST.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\WinXPButtonST.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\ButtonSt\WinXPButtonST.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\MODULE\gui\CustomSpinButton.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\CustomSpinButton.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\MySmartEdit.cpp
# End Source File
# Begin Source File

SOURCE=.\MODULE\gui\MySmartEdit.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\MODULE\BaseDat.h
# End Source File
# Begin Source File

SOURCE=.\MODULE\prfunc.h
# End Source File
# End Group
# Begin Group "kernel"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\kernel\globalobj.cpp
# End Source File
# Begin Source File

SOURCE=.\kernel\globalobj.h
# End Source File
# Begin Source File

SOURCE=.\kernel\progdata.cpp
# End Source File
# Begin Source File

SOURCE=.\kernel\progdata.h
# End Source File
# Begin Source File

SOURCE=.\kernel\sysdata.cpp
# End Source File
# Begin Source File

SOURCE=.\kernel\sysdata.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\ReadMe.txt
# End Source File
# End Target
# End Project
