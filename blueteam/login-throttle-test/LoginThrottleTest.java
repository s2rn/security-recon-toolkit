import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URI;
import java.net.URL;
import java.nio.charset.StandardCharsets;

public class LoginThrottleTest {
    public static void main(String[] args) throws Exception {
        if (args.length < 2) {
            System.err.println("usage: java LoginThrottleTest <url> <attempts> [postBodyTemplate]");
            System.err.println("sends rapid POST requests and reports whether the server starts throttling");
            System.exit(1);
        }

        String urlStr = args[0];
        int attempts = Integer.parseInt(args[1]);
        String bodyTemplate = args.length > 2 ? args[2] : "username=test&password=wrong%d";

        int[] statusCounts = new int[600];
        long start = System.currentTimeMillis();
        int firstThrottleAt = -1;

        for (int i = 0; i < attempts; i++) {
            String body = String.format(bodyTemplate, i);
            int status = post(urlStr, body);
            if (status >= 0 && status < statusCounts.length) {
                statusCounts[status]++;
            }
            if ((status == 429 || status == 403) && firstThrottleAt < 0) {
                firstThrottleAt = i;
            }
        }

        long elapsed = System.currentTimeMillis() - start;
        System.out.println("sent " + attempts + " requests in " + elapsed + " ms");
        for (int i = 0; i < statusCounts.length; i++) {
            if (statusCounts[i] > 0) {
                System.out.println("status " + i + ": " + statusCounts[i] + " time(s)");
            }
        }
        if (firstThrottleAt >= 0) {
            System.out.println("throttling observed starting at attempt #" + firstThrottleAt);
        } else {
            System.out.println("no throttling status codes (429/403) observed -- endpoint may lack rate limiting");
        }
    }

    private static int post(String urlStr, String body) {
        try {
            URL url = URI.create(urlStr).toURL();
            HttpURLConnection conn = (HttpURLConnection) url.openConnection();
            conn.setRequestMethod("POST");
            conn.setDoOutput(true);
            conn.setConnectTimeout(3000);
            conn.setReadTimeout(3000);
            conn.setRequestProperty("Content-Type", "application/x-www-form-urlencoded");
            byte[] data = body.getBytes(StandardCharsets.UTF_8);
            try (OutputStream os = conn.getOutputStream()) {
                os.write(data);
            }
            int status = conn.getResponseCode();
            conn.disconnect();
            return status;
        } catch (Exception e) {
            return -1;
        }
    }
}
