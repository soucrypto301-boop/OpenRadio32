@echo off
title OpenRadio32 - LittleFS Builder

echo.
echo ==========================================
echo      OpenRadio32 - LittleFS Builder
echo ==========================================
echo.

set PROJECT=C:\Users\pjlos\Downloads\OpenRadio32
set MKLITTLEFS=C:\Users\pjlos\OneDrive\Documentos\ArduinoData\packages\esp32\tools\mklittlefs\4.0.2-db0513a\mklittlefs.exe

echo.
echo A gerar LittleFS...
echo.

"%MKLITTLEFS%" ^
-c "%PROJECT%\data" ^
-p 256 ^
-b 4096 ^
-s 0xE0000 ^
"%PROJECT%\littlefs.bin"

if %ERRORLEVEL% neq 0 (
    echo.
    echo **************************************
    echo ERRO ao gerar littlefs.bin
    echo **************************************
    pause
    exit /b %ERRORLEVEL%
)

echo.
echo ==========================================
echo Build concluido com sucesso!
echo ==========================================
echo.
echo Ficheiro criado:
echo.
echo %PROJECT%\littlefs.bin
echo.
pause