@echo off
rem =============================================================================
rem  DONDE SE PONE
rem    En la carpeta que contiene SSRoot. Si no encuentra SSRoot\_pub junto a
rem    el, no hace nada
rem
rem  QUE HACE
rem    1. Configura el Explorador de archivos para que muestre los archivos
rem       ocultos y las extensiones de archivo (solo para el usuario actual).
rem    3. Fija la variable de entorno AAComm a [esta carpeta]\SSRoot\_pub\_comm\
rem
rem  OJO CON AAComm
rem    El valor DEBE terminar en barra invertida: los proyectos la usan sin
rem    separador ($(AAComm)inc, $(AAComm)lib\sslib\...). En setx, una barra
rem    justo antes de las comillas finales se come las comillas; por eso lleva
rem    doble barra, que setx guarda como una sola.
rem
rem    Visual Studio lee las variables de entorno al arrancar: si estaba
rem    abierto, hay que cerrarlo y volver a abrirlo.
rem =============================================================================
setlocal EnableExtensions DisableDelayedExpansion
title Software de Sistemas, fijar AAComm

rem  %~dp0 es la carpeta de este archivo, terminada en barra. No depende de la
rem  carpeta actual (con "Ejecutar como administrador" seria System32).
set "RAIZ=%~dp0SSRoot\"
set "COMM=%RAIZ%_pub\_comm"
set "AVISOS=0"

echo =================================================================
echo  Fijar AAComm
echo  Carpeta: %RAIZ%
echo =================================================================
echo.

if exist "%RAIZ%_pub\" goto :HayPub
echo   [ERROR] No existe la carpeta _pub en %RAIZ%
echo           Este archivo debe estar en la carpeta que contiene SSRoot.
echo           No se hace nada.
set "AVISOS=1"
goto :Fin
:HayPub

rem ===================== 1. Explorador de archivos ============================
rem  Son valores del usuario actual en la clave del registro
rem  HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced
rem    Hidden      = 1   mostrar archivos y carpetas ocultos  (2 = no)
rem    HideFileExt = 0   mostrar las extensiones de archivo   (1 = no)
rem  No hace falta ser administrador. Se comprueba leyendolos despues. Las
rem  ventanas del Explorador ya abiertas se intentan actualizar; si alguna no
rem  cambia, basta con pulsar F5 en ella o volver a abrirla.
echo --- 1. Explorador de archivos -----------------------------------------------
set "EXPADV=HKCU\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced"
reg add "%EXPADV%" /v Hidden /t REG_DWORD /d 1 /f >nul 2>&1
reg add "%EXPADV%" /v HideFileExt /t REG_DWORD /d 0 /f >nul 2>&1
set "V_HIDDEN="
set "V_EXT="
for /f "tokens=3" %%v in ('reg query "%EXPADV%" /v Hidden 2^>nul ^| find /i "REG_DWORD"') do set "V_HIDDEN=%%v"
for /f "tokens=3" %%v in ('reg query "%EXPADV%" /v HideFileExt 2^>nul ^| find /i "REG_DWORD"') do set "V_EXT=%%v"
if not "%V_HIDDEN%"=="0x1" goto :ErrorExplorador
if not "%V_EXT%"=="0x0" goto :ErrorExplorador
powershell.exe -NoProfile -Command "(New-Object -ComObject Shell.Application).Windows() | ForEach-Object { $_.Refresh() }" >nul 2>&1
echo   [ OK ] El Explorador muestra los archivos ocultos y las extensiones.
echo   [ !! ] Si alguna ventana del Explorador abierta no lo muestra, pulse F5.
goto :FinExplorador
:ErrorExplorador
echo   [ERROR] No se ha podido cambiar la configuracion del Explorador.
set "AVISOS=1"
:FinExplorador
echo.

rem ======================== 3. Variable AAComm =================================
echo --- 3. Variable de entorno AAComm ------------------------------------------
if exist "%COMM%\inc\" goto :CommOk
echo   [ERROR] No existe %COMM%\inc
echo           No se cambia AAComm.
set "AVISOS=1"
goto :Resumen
:CommOk
setx AAComm "%COMM%\\" >nul 2>&1
if errorlevel 1 goto :ErrorSetx
set "AAComm=%COMM%\"
echo   [ OK ] AAComm = %COMM%\
echo   [ !! ] Si Visual Studio estaba abierto, cierrelo y vuelva a abrirlo:
echo          los programas ya en marcha no ven el nuevo valor.
goto :Resumen
:ErrorSetx
echo   [ERROR] No se ha podido fijar AAComm con setx.
set "AVISOS=1"

rem ============================== Resumen =====================================
:Resumen
echo.
if "%AVISOS%"=="0" echo   TERMINADO SIN ERRORES.
if "%AVISOS%"=="1" echo   TERMINADO CON ERRORES O AVISOS: lea el texto anterior.

:Fin
echo.
pause
endlocal & exit /b %AVISOS%