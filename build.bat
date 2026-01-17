@echo off
echo Compilation de l'implementation du graphe...
gcc main.c graphe.c securite.c -o app.exe
if %ERRORLEVEL% NEQ 0 (
    echo Echec de la compilation !
    exit /b %ERRORLEVEL%
)
echo Compilation reussie. Lancement de l'application...
echo.
.\app.exe
