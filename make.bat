@echo off
setlocal
cd /d "%~dp0" || exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic src/main.c src/lexer.c src/parser.c src/ast_gen.c src/type_checker.c src/symbol_table.c src/lib.c -o fun.exe
if errorlevel 1 exit /b 1
echo Build successful: fun.exe
