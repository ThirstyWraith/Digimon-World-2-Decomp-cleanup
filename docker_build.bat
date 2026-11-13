@echo off
setlocal
pushd "%~dp0"
if errorlevel 1 exit /b %errorlevel%

docker compose build %* builder
set "dw2_exit_code=%errorlevel%"
popd
exit /b %dw2_exit_code%
