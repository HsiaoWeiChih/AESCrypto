package IPMIView20.algo.jni;

public class NativeAESCrypto
{
    // static
    // {
    //     System.loadLibrary("AESCrypto");
    // }

    // public NativeAESCrypto() {
    //     try {
    //         System.loadLibrary("AESCrypto");
    //     } catch (UnsatisfiedLinkError e) {
    //         throw new RuntimeException("Failed to load native library AESCrypto", e);
    //     }
    // }

    static {
    try {
        System.loadLibrary("AESCrypto");
    } catch (UnsatisfiedLinkError e) {
        throw new RuntimeException("Failed to load native library AESCrypto", e);
    }
}

    public native byte[] getKey();

    public native byte[] getIv();

    public native String encrypt(String plaintext);

    public native String decrypt(String ciphertext);

    public String toASCII(String str) {
        
        StringBuilder asciiStringBuilder = new StringBuilder();
        for (int i = 0; i < str.length(); i++) {
            char c = str.charAt(i);
            asciiStringBuilder.append(Integer.toHexString((int) c));
        }
        return asciiStringBuilder.toString();
    }

    public static void main(String[] args)
    {
        NativeAESCrypto aes = new NativeAESCrypto();
        // byte[] key = aes.getKey();
        // StringBuilder sbKey = new StringBuilder();
        // for (byte b : key) {
        //     sbKey.append(String.format("0x%02x ", b & 0xFF));
        // }
        // System.out.println("key = " + sbKey.toString());

        // byte[] iv = aes.getIv();
        // StringBuilder sIv = new StringBuilder();
        // for (byte b : iv) {
        //     sIv.append(String.format("0x%02x ", b & 0xFF));
        // }
        // System.out.println("iv = " + sIv.toString());

        // -------------------
        String ascii = aes.toASCII("test");
        String ciphertext = aes.encrypt(ascii);
        System.out.println("encrypt text = " + ciphertext);

        String plaintext = aes.decrypt(ciphertext);
        System.out.println("decrypt text = " + plaintext);
    }

    private native byte[] getByteArray(int index);
}