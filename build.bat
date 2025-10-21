@echo off
REM ===================================================
REM  Java JNI Build Script for NativeAESCrypto
REM  Author: Stephen
REM  Date: 2025.10.21
REM ===================================================

REM -- 確認 JAVA_HOME 是否存在
if "%JAVA_HOME%"=="" (
    echo [ERROR] JAVA_HOME not set. Please set JAVA_HOME environment variable.
    pause
    exit /b 1
)

REM -- Step 1: Compile Java and generate header file
echo [1/4] Compiling Java class and generating header...
javac -h . IPMIView20\algo\jni\NativeAESCrypto.java
if errorlevel 1 (
    echo [ERROR] Java compile failed.
    pause
    exit /b 1
)

REM -- Step 2: Compile C++ source files
echo [2/4] Compiling C++ JNI code...
g++ -std=c++20 -I"%JAVA_HOME%\include" -I"%JAVA_HOME%\include\win32" -I. -O2 -c IPMIView20\algo\jni\IPMIView20_algo_jni_NativeAESCrypto.cpp -o IPMIView20\algo\jni\IPMIView20_algo_jni_NativeAESCrypto.o -m64
if errorlevel 1 (
    echo [ERROR] g++ compile (JNI) failed.
    pause
    exit /b 1
)

echo [3/4] Compiling AES implementation...
g++ -c AES\AES.cpp -o AES\AES.o -m64
if errorlevel 1 (
    echo [ERROR] g++ compile (AES) failed.
    pause
    exit /b 1
)

REM -- Step 3: Link shared library
echo [4/4] Linking DLL...
g++ -shared -o IPMIView20\algo\jni\AESCrypto.dll IPMIView20\algo\jni\IPMIView20_algo_jni_NativeAESCrypto.o AES\AES.o -m64
if errorlevel 1 (
    echo [ERROR] DLL linking failed.
    pause
    exit /b 1
)

REM -- Step 4: Run Java test
echo [RUN] Running Java test class...
java -cp . -Djava.library.path="IPMIView20\algo\jni" IPMIView20.algo.jni.NativeAESCrypto
if errorlevel 1 (
    echo [ERROR] Java run failed.
    pause
    exit /b 1
)

echo ===================================================
echo Build and execution complete!
pause
