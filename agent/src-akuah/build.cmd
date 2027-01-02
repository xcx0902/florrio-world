@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "TEMP=%CD%\build\tmp"
set "TMP=%TEMP%"
if not exist "%TEMP%" mkdir "%TEMP%"
if not defined WASM_LLVM_BIN if defined EMSDK set "WASM_LLVM_BIN=%EMSDK%\upstream\bin"
if not defined WASM_LLVM_BIN if exist "D:\emsdk\upstream\bin\clang++.exe" set "WASM_LLVM_BIN=D:\emsdk\upstream\bin"
python -B tools\build.py %*
set "code=%ERRORLEVEL%"
popd
exit /b %code%
