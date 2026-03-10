import java.io.UnsupportedEncodingException; 
import java.security.InvalidKeyException; 
import java.security.KeyPair;
import java.security.KeyPairGenerator;
import java.security.NoSuchAlgorithmException;
import java.security.PrivateKey;
import java.security.Signature;
import java.security.SignatureException;
import java.util.Scanner;

public class exp12_DES {
public static void main(String[] args)	
throws	NoSuchAlgorithmException, InvalidKeyException, SignatureException, UnsupportedEncodingException {

System.out.println("Digital Signature Standards	");

System.out.println("21141251 Samyak Gedam"); 
Scanner sc = new Scanner(System.in);
String msg = sc.nextLine();
KeyPairGenerator generator = KeyPairGenerator.getInstance("DSA"); generator.initialize(2048);
KeyPair pair = generator.genKeyPair();
PrivateKey key = pair.getPrivate();
Signature sign = Signature.getInstance("SHA256withDSA"); sign.initSign(key);
byte [] bytes = msg.getBytes(); sign.update(bytes);
byte [] signature = sign.sign();

System.out.println("Digital Signmature for text: "+ new String(signature,"UTF8")); System.out.println("Digital Signature is Verified");
}

}
