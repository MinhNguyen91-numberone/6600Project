 :: 0_uniflash.bat
::************************************************
TITLE TI Flash(%1)
:START
:: setting uniflash path
set UniflashToolRoot=C:\ti\uniflash_4.5.0_0\
:: setting for dslite.exe path
:: set UniflashPackageRoot= .\FW\uniflash_windows\ccs_base\DebugServer\bin\
set UniflashPackageRoot= %4uniflash_windows\ccs_base\DebugServer\bin\
:: setting for parameters
::set ConfigsFile= .\FW\uniflash_windows\user_files\configs\awr1642.ccxml
set ConfigsFile= %4uniflash_windows\user_files\configs\awr1642.ccxml
:: setting com port #
::set settingsFile=.\FW\generated.ufsettings
set settings= %4TI_COM%2.txt
@echo off
cls

:FLASH
:: pushd  %UniflashPackageRoot%
%UniflashPackageRoot%dslite.exe flash -c %ConfigsFile% -l %settings% -s VerifyAfterProgramLoad=2 -n 1 -e -f %3%,1

IF %ERRORLEVEL% NEQ 0 goto FAIL(
:OK
rem echo %Errorlevel%
rem if %2==()title OK else title OK(%2)
title OK(%1)
exit /b 0

:FAIL
more
echo RADAR Firmware download Fail
title FAIL(%1)
pause
exit /b 1
