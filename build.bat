@echo off
setlocal enabledelayedexpansion

echo ====================================
echo Building JNI and C++ Project
echo ====================================
echo.

REM Step 1: Compile Java and generate JNI header
echo [Step 1/4] Compiling Java and generating JNI header...
REM javac -h . IPMIView20/algo/jni/NativeAESCrypto.java
pushd IPMIView20\algo\jni
javac -h . NativeAESCrypto.java
popd
if errorlevel 1 (
    echo ERROR: Java compilation failed
    exit /b 1
)
echo Done!
echo.

REM Step 2: Compile C++ object files
echo [Step 2/4] Compiling C++ object files...
g++ -std=c++20 -I"%JAVA_HOME%\include" -I"%JAVA_HOME%\include\win32" -I. -O2 -c IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.cpp -o IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o -m64
if errorlevel 1 (
    echo ERROR: JNI C++ compilation failed
    exit /b 1
)

g++ -c AES/AES.cpp -o AES/AES.o
if errorlevel 1 (
    echo ERROR: AES C++ compilation failed
    exit /b 1
)
echo Done!
echo.

REM Step 3: Link and create DLL
echo [Step 3/4] Linking and creating DLL...
REM g++ -shared -o IPMIView20/algo/jni/AESCrypto.dll IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o AES/AES.o -m64
g++ -shared -o IPMIView20/algo/jni/AESCrypto.dll IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o AES/AES.o -m64 -static-libgcc -static-libstdc++ -Wl,-Bstatic -lstdc++ -lpthread -Wl,-Bdynamic
if errorlevel 1 (
    echo ERROR: DLL linking failed
    exit /b 1
)
echo Done!
echo.

REM Step 4: Run Java program
echo [Step 4/4] Running Java program...
echo ====================================
java -cp . -Djava.library.path="IPMIView20/algo/jni" IPMIView20.algo.jni.NativeAESCrypto
if errorlevel 1 (
    echo ERROR: Java program execution failed
    exit /b 1
)

echo.
echo ====================================
echo All steps completed successfully!
echo ====================================

endlocal