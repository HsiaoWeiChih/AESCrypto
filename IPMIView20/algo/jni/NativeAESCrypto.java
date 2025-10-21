package IPMIView20.algo.jni;

public class NativeAESCrypto
{
    static
    {
        System.loadLibrary("AESCrypto");
    }

    public native byte[] getKey();

    public native byte[] getIv();

    public static String toASCII(String str) {
        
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
        byte[] key = aes.getKey();
        StringBuilder sbKey = new StringBuilder();
        for (byte b : key) {
            sbKey.append(String.format("0x%02x ", b & 0xFF));
        }
        System.out.println("key = " + sbKey.toString());

        byte[] iv = aes.getIv();
        StringBuilder sIv = new StringBuilder();
        for (byte b : iv) {
            sIv.append(String.format("0x%02x ", b & 0xFF));
        }
        System.out.println("iv = " + sIv.toString());

        byte[] ori_iv = new byte[]{1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
        StringBuilder iviv = new StringBuilder();
        for (byte b : ori_iv) {
            iviv.append(String.format("0x%02x ", b & 0xFF));
        }
        System.out.println("iv = " + iviv.toString());

        // -------------------
        aes.encrypt("test", "supermicro123456", "1");
    }

    public native String encrypt(String plaintext, String key, String iv);

    private native String decrypt(String ciphertext, String key, String iv);

    private native byte[] getByteArray(int index);
}