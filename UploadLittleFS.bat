@echo off
title OpenRadio32 - Upload LittleFS
color 0A

echo.
echo ============================================
echo          OpenRadio32 LittleFS Upload
echo ============================================
echo.

set PORT=COM10

set MKLITTLEFS=C:\Users\pjlos\OneDrive\Documentos\ArduinoData\packages\esp32\tools\mklittlefs\4.0.2-db0513a\mklittlefs.exe
set ESPTOOL=C:\Users\pjlos\OneDrive\Documentos\ArduinoData\packages\esp32\tools\esptool_py\5.3.0\esptool.exe

set IMAGE=littlefs.bin
set SIZE=0xE0000
set OFFSET=0x310000

echo [1/2] A gerar imagem LittleFS...
echo.

"%MKLITTLEFS%" -c data -b 4096 -p 256 -s %SIZE% %IMAGE%

if errorlevel 1 (
    echo.
    echo ERRO ao gerar a imagem LittleFS.
    pause
    exit /b
)

echo.
echo [2/2] A gravar LittleFS no ESP32...
echo.

"%ESPTOOL%" ^
--chip esp32s3 ^
--port %PORT% ^
--baud 921600 ^
write_flash ^
%OFFSET% ^
%IMAGE%

if errorlevel 1 (
    echo.
    echo ERRO durante o upload.
    pause
    exit /b
)

echo.
echo ============================================
echo      Upload concluido com sucesso!
echo ============================================
pause