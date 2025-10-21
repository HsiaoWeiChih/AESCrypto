@echo off
echo Cleaning JNI build artifacts...

REM -- Delete .o files recursively
for /R %%f in (*.o) do (
    echo Deleting %%f
    del /F /Q "%%f"
)

REM -- Delete .class files recursively
for /R %%f in (*.class) do (
    echo Deleting %%f
    del /F /Q "%%f"
)

REM -- Delete .dll files recursively
for /R %%f in (*.dll) do (
    echo Deleting %%f
    del /F /Q "%%f"
)

REM -- Delete JNI generated .h files only
del /F /Q "IPMIView20\algo\jni\IPMIView20_algo_jni_*.h"

echo Clean complete!
pause
