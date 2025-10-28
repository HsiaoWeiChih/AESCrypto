1. Compile and create JNI header
javac -h . IPMIView20/algo/jni/NativeAESCrypto.java

2. compile cpp
g++ -std=c++20 -I"%JAVA_HOME%\include" -I"%JAVA_HOME%\include\win32" -I. -O2 -c IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.cpp -o IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o -m64
g++ -c AES/AES.cpp -o AES/AES.o

3. link
g++ -shared -o IPMIView20/algo/jni/AESCrypto.dll IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o AES/AES.o -m64
3.1 靜態連結
g++ -shared -o IPMIView20/algo/jni/AESCrypto.dll IPMIView20/algo/jni/IPMIView20_algo_jni_NativeAESCrypto.o AES/AES.o -m64 -static-libgcc -static-libstdc++ -Wl,-Bstatic -lstdc++ -lpthread -Wl,-Bdynamic

4. run
java -cp . -Djava.library.path="IPMIView20/algo/jni" IPMIView20.algo.jni.NativeAESCrypto

future plan:
- add 32-bit DLL
- cross-platform compatibility for Windows and Linux