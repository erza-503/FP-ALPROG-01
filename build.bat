@echo off
echo Mengompilasi FP-ALPROG-01 Spotify...
g++ main.cpp -o spotify.exe -lwinmm
if %errorlevel% neq 0 (
    echo [GAGAL] Pastikan g++ (MinGW) sudah terinstal.
    pause
    exit /b 1
)
echo [BERHASIL] Jalankan dengan mengetik: spotify.exe
pause
