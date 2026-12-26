import java.io.IOException;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.util.ArrayList;
import java.util.List;

public class PortTest {
    public static void main(String[] args) throws InterruptedException {
        if (args.length < 2) {
            System.err.println("usage: java PortTest <host> <port1,port2,...> [timeoutMs]");
            System.exit(1);
        }

        String host = args[0];
        String[] portStrs = args[1].split(",");
        int timeout = args.length > 2 ? Integer.parseInt(args[2]) : 1000;

        List<Thread> threads = new ArrayList<>();
        for (String ps : portStrs) {
            int port = Integer.parseInt(ps.trim());
            Thread t = new Thread(() -> checkPort(host, port, timeout));
            threads.add(t);
            t.start();
        }
        for (Thread t : threads) {
            t.join();
        }
    }

    private static void checkPort(String host, int port, int timeoutMs) {
        try (Socket socket = new Socket()) {
            socket.connect(new InetSocketAddress(host, port), timeoutMs);
            System.out.println(host + ":" + port + " open");
        } catch (IOException e) {
            System.out.println(host + ":" + port + " closed");
        }
    }
}
