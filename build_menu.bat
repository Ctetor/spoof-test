@echo off
set "VS=C:\Program Files\Microsoft Visual Studio\18\Insiders"
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul

set "INC_KM=C:\Users\user\.nuget\packages\microsoft.windows.wdk.x64\10.0.28000.3231\c\Include\10.0.28000.0\km"
set "INC_SH=C:\Users\user\.nuget\packages\microsoft.windows.sdk.cpp\10.0.28000.3231\c\Include\10.0.28000.0\shared"
set "INC_UCRT=C:\Users\user\.nuget\packages\microsoft.windows.sdk.cpp\10.0.28000.3231\c\Include\10.0.28000.0\ucrt"
set "INC_UM=C:\Users\user\.nuget\packages\microsoft.windows.sdk.cpp\10.0.28000.3231\c\Include\10.0.28000.0\um"

cl /nologo /O2 /MT /DUNICODE /D_UNICODE /I"%INC_UCRT%" /I"%INC_SH%" /I"%INC_UM%" /I"%INC_KM%" menu.c /Fe:menu.exe
pause