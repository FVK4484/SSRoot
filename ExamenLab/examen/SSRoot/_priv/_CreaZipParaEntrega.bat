@echo off
rem =============================================================================
rem  _CreaZipParaEntrega.bat
rem
rem  DONDE ESTA LA CARPETA DEL ALUMNO
rem    Se calcula a partir de la variable de entorno AAComm, que fija
rem    _0_IniciaExamen.bat y vale [carpeta del examen]\SSRoot\_pub\_comm\
rem    La carpeta del alumno es [carpeta del examen]\SSRoot\_priv\nusuario
rem    No depende de donde este este .bat.
rem
rem  QUE HACE
rem    1. Pide el UVUS del alumno: solo letras sin tilde y numeros. Lo pasa a
rem       minusculas y pide confirmacion.
rem    2. Comprueba que existe la carpeta nusuario.
rem    3. Borra las carpetas .vs que haya dentro de nusuario, a cualquier
rem       profundidad. Si alguna no se puede borrar, Visual Studio la tiene
rem       abierta: pide cerrarlo y lo vuelve a intentar hasta que se borren.
rem    4. Borra las carpetas x64 que haya dentro de nusuario, de la misma
rem       forma: si alguna no se puede borrar, pide cerrar Visual Studio y
rem       los programas compilados que esten en ejecucion, y reintenta.
rem    5. Comprime la carpeta nusuario en UVUS.zip, junto a nusuario, en
rem       [carpeta del examen]\SSRoot\_priv: dentro del .zip esta la carpeta
rem       nusuario con todo su contenido. Si ya existia, lo sustituye.
rem       Lo hace PowerShell, entrada a entrada, para que las rutas internas
rem       usen la barra normal y entren tambien los archivos ocultos.
rem =============================================================================
setlocal EnableExtensions DisableDelayedExpansion
title Software de Sistemas - Crear zip de entrega
set "AVISOS=0"

echo =================================================================
echo  Crear el .zip de entrega
echo =================================================================
echo.

rem ======================== 1. UVUS ============================================
echo --- 1. UVUS -----------------------------------------------------------------
:PideUvus
set "UVUS="
set /p "UVUS=  Escriba su UVUS (usuario virtual de la US): "
if not defined UVUS goto :PideUvus
rem  Solo letras sin tilde y numeros. Se comprueba quitando esos caracteres:
rem  si queda algo, no vale. Con expansion retardada, cualquier caracter
rem  especial que se haya tecleado no rompe el .bat.
setlocal EnableDelayedExpansion
set "RESTO=!UVUS!"
for %%c in (a b c d e f g h i j k l m n o p q r s t u v w x y z 0 1 2 3 4 5 6 7 8 9) do if defined RESTO set "RESTO=!RESTO:%%c=!"
if not defined RESTO goto :UvusValido
endlocal
echo   [ERROR] El UVUS solo puede tener letras sin tilde y numeros, sin espacios.
goto :PideUvus
:UvusValido
rem  A minusculas: la sustitucion no distingue mayusculas, A se cambia por a
for %%c in (a b c d e f g h i j k l m n o p q r s t u v w x y z) do set "UVUS=!UVUS:%%c=%%c!"
for /f "delims=" %%u in ("!UVUS!") do endlocal & set "UVUS=%%u"
choice /C SN /N /M "  Su UVUS es %UVUS%. Es correcto? [S/N] "
if errorlevel 2 goto :PideUvus
echo.

rem ======================== 2. Carpeta nusuario ===============================
echo --- 2. Carpeta nusuario -----------------------------------------------------
set "COMM=%AAComm%"
if defined COMM goto :HayAAComm
rem  Si esta ventana se abrio antes de ejecutar _0_IniciaExamen.bat, no tiene
rem  AAComm en su entorno: se lee del registro, donde la guarda setx.
for /f "tokens=2,*" %%a in ('reg query "HKCU\Environment" /v AAComm 2^>nul ^| find /i "REG_"') do set "COMM=%%b"
if defined COMM goto :HayAAComm
echo   [ERROR] No esta definida la variable de entorno AAComm.
echo           Ejecute antes _0_IniciaExamen.bat, en la carpeta del examen.
set "AVISOS=1"
goto :Resumen
:HayAAComm
rem  AAComm = [carpeta del examen]\SSRoot\_pub\_comm\  SSRoot esta dos niveles
rem  por encima de _comm. El modificador ~f del for resuelve los dos ..
if not "%COMM:~-1%"=="\" set "COMM=%COMM%\"
for %%I in ("%COMM%..\..") do set "SSROOT=%%~fI"
set "NUSU=%SSROOT%\_priv\nusuario"
echo   AAComm  = %COMM%
echo   Carpeta = %NUSU%
if exist "%SSROOT%\_pub\_comm\inc\" goto :CommValido
echo   [ERROR] AAComm no apunta a la carpeta SSRoot\_pub\_comm de un examen.
echo           Ejecute antes _0_IniciaExamen.bat, en la carpeta del examen.
set "AVISOS=1"
goto :Resumen
:CommValido
if exist "%NUSU%\" goto :NusuOk
echo   [ERROR] No existe la carpeta nusuario.
set "AVISOS=1"
goto :Resumen
:NusuOk
echo   [ OK ] Existe la carpeta nusuario.
echo.

rem ======================== 3. Borrar carpetas .vs =============================
rem  "dir /ad" encuentra tambien las carpetas ocultas (.vs lo es);
rem  "for /d" no las ve. Se comprueba "if exist" antes de borrar por si ya se
rem  borro al eliminar una carpeta que la contenia. "rd" no siempre devuelve
rem  error si deja archivos sin borrar: por eso se comprueba despues si la
rem  carpeta sigue existiendo.
echo --- 3. Carpetas .vs de nusuario ---------------------------------------------
:BorraVS
set "FALLO=0"
set "N=0"
for /f "delims=" %%D in ('dir /s /b /ad "%NUSU%\.vs" 2^>nul') do (
    if exist "%%D\" (
        set /a N+=1
        rd /s /q "%%D" 2>nul
        if exist "%%D\" (
            echo   [ERROR] No se ha podido borrar: %%D
            set "FALLO=1"
        ) else (
            echo   [ OK ] Borrada: %%D
        )
    )
)
if "%N%"=="0" echo   [ OK ] No hay carpetas .vs.
if "%FALLO%"=="0" goto :VSOk
echo.
echo   *****************************************************************
echo   ** No se ha podido borrar alguna carpeta .vs: Visual Studio la **
echo   ** tiene abierta. CIERRE VISUAL STUDIO y pulse R para volver a  **
echo   ** intentarlo.                                                  **
echo   *****************************************************************
choice /C RC /N /M "  R = reintentar,  C = cancelar sin crear el .zip: "
if errorlevel 2 goto :Cancelado
echo.
goto :BorraVS
:VSOk
echo.

rem ======================== 4. Borrar carpetas x64 ============================
echo --- 4. Carpetas x64 de nusuario ---------------------------------------------
:BorraX64
set "FALLO=0"
set "N=0"
for /f "delims=" %%D in ('dir /s /b /ad "%NUSU%\x64" 2^>nul') do (
    if exist "%%D\" (
        set /a N+=1
        rd /s /q "%%D" 2>nul
        if exist "%%D\" (
            echo   [ERROR] No se ha podido borrar: %%D
            set "FALLO=1"
        ) else (
            echo   [ OK ] Borrada: %%D
        )
    )
)
if "%N%"=="0" echo   [ OK ] No hay carpetas x64.
if "%FALLO%"=="0" goto :X64Ok
echo.
echo   *****************************************************************
echo   ** No se ha podido borrar alguna carpeta x64. CIERRE VISUAL    **
echo   ** STUDIO y los programas compilados que esten en ejecucion, y **
echo   ** pulse R para volver a intentarlo.                           **
echo   *****************************************************************
choice /C RC /N /M "  R = reintentar,  C = cancelar sin crear el .zip: "
if errorlevel 2 goto :Cancelado
echo.
goto :BorraX64
:X64Ok
echo.

rem ======================== 5. Crear UVUS.zip =================================
echo --- 5. Crear %UVUS%.zip ------------------------------------------------------
set "ZIP=%SSROOT%\_priv\%UVUS%.zip"
echo   Archivo = %ZIP%
rem  Las rutas se pasan a PowerShell en variables de entorno, no en la linea
rem  de ordenes: asi no hay problemas con espacios ni comillas. El codigo se
rem  monta por partes en PS para que se pueda leer.
set "ZS_ORIGEN=%NUSU%"
set "ZS_ZIP=%ZIP%"
set "PS=$ErrorActionPreference='Stop'; $o=$env:ZS_ORIGEN; $z=$env:ZS_ZIP; $n=0; $rc=0;"
set "PS=%PS% $b=Split-Path -Leaf $o;"
set "PS=%PS% try {"
set "PS=%PS%   Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem;"
set "PS=%PS%   if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force };"
set "PS=%PS%   $fs=[System.IO.File]::Open($z, 'CreateNew');"
set "PS=%PS%   try {"
set "PS=%PS%     $za=New-Object System.IO.Compression.ZipArchive($fs, [System.IO.Compression.ZipArchiveMode]::Create);"
set "PS=%PS%     try {"
set "PS=%PS%       [void]$za.CreateEntry($b + '/');"
set "PS=%PS%       foreach ($f in Get-ChildItem -LiteralPath $o -Recurse -Force -File) {"
set "PS=%PS%         $r=$b + '/' + $f.FullName.Substring($o.Length + 1).Replace('\', '/');"
set "PS=%PS%         [void][System.IO.Compression.ZipFileExtensions]::CreateEntryFromFile($za, $f.FullName, $r, 'Optimal');"
set "PS=%PS%         $n++"
set "PS=%PS%       }"
set "PS=%PS%     } finally { $za.Dispose() }"
set "PS=%PS%   } finally { $fs.Dispose() };"
set "PS=%PS%   Write-Host ('  [ OK ] ' + $n + ' archivos comprimidos.')"
set "PS=%PS% } catch {"
set "PS=%PS%   Write-Host ('  [ERROR] ' + $_.Exception.Message);"
set "PS=%PS%   if (Test-Path -LiteralPath $z) { Remove-Item -LiteralPath $z -Force -ErrorAction SilentlyContinue };"
set "PS=%PS%   $rc=1"
set "PS=%PS% };"
set "PS=%PS% exit $rc"
powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "%PS%"
if errorlevel 1 goto :ErrorZip
if not exist "%ZIP%" goto :ErrorZip
echo.
echo   Este es el archivo que debe entregar:
echo      %ZIP%
goto :Resumen
:ErrorZip
echo   [ERROR] No se ha podido crear %ZIP%
echo           Cierre Visual Studio y los programas que tengan abiertos
echo           archivos de nusuario, y vuelva a ejecutar este archivo.
set "AVISOS=1"
goto :Resumen

:Cancelado
echo.
echo   [AVISO] Cancelado: no se ha creado el .zip.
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
