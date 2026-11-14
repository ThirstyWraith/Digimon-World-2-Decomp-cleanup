@echo off
setlocal
pushd "%~dp0"
if errorlevel 1 exit /b %errorlevel%

set "dw2_default_command="
if "%~1"=="" set "dw2_default_command=bash"
docker compose run --rm builder %dw2_default_command% %*
set "dw2_exit_code=%errorlevel%"
popd
exit /b %dw2_exit_code%
