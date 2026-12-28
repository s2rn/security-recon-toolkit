import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.InetSocketAddress;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;

public class BannerScan {
    public static void main(String[] args) throws InterruptedException {
        if (args.length < 2) {
            System.err.println("usage: java BannerScan <host> <port1,port2,...> [timeoutMs]");
            System.exit(1);
        }

        String host = args[0];
        String[] portStrs = args[1].split(",");
        int timeout = args.length > 2 ? Integer.parseInt(args[2]) : 2000;

        List<Thread> threads = new ArrayList<>();
        for (String ps : portStrs) {
            int port = Integer.parseInt(ps.trim());
            Thread t = new Thread(() -> grab(host, port, timeout));
            threads.add(t);
            t.start();
        }
        for (Thread t : threads) {
            t.join();
        }
    }

    private static void grab(String host, int port, int timeoutMs) {
        try (Socket socket = new Socket()) {
            socket.connect(new InetSocketAddress(host, port), timeoutMs);
            socket.setSoTimeout(timeoutMs);
            BufferedReader reader = new BufferedReader(
                    new InputStreamReader(socket.getInputStream(), StandardCharsets.UTF_8));
            String line = reader.readLine();
            if (line != null) {
                System.out.println(host + ":" + port + " banner: " + line);
            } else {
                System.out.println(host + ":" + port + " open, no banner offered");
            }
        } catch (java.net.SocketTimeoutException e) {
            System.out.println(host + ":" + port + " open, no banner within timeout");
        } catch (IOException e) {
            System.out.println(host + ":" + port + " closed/unreachable");
        }
    }
}
