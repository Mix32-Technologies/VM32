cd src
clang++ main.cpp -o ../release/vm32-x64.exe -O2
cd ..
start release/vm32-x64.exe
echo %ERRORLEVEL%