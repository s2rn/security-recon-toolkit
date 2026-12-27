import java.io.IOException;
import java.net.HttpURLConnection;
import java.net.URI;
import java.net.URL;

public class StatusCodeMap {
    public static void main(String[] args) throws IOException {
        if (args.length < 1) {
            System.err.println("usage: java StatusCodeMap <url>");
            System.exit(1);
        }

        String[] methods = {"GET", "POST", "PUT", "DELETE", "OPTIONS", "TRACE", "PATCH", "HEAD"};
        URL url = URI.create(args[0]).toURL();

        for (String method : methods) {
            try {
                HttpURLConnection conn = (HttpURLConnection) url.openConnection();
                conn.setRequestMethod(method);
                conn.setConnectTimeout(5000);
                conn.setReadTimeout(5000);
                int status = conn.getResponseCode();
                String allow = conn.getHeaderField("Allow");
                System.out.println(method + " -> " + status + (allow != null ? "  Allow: " + allow : ""));
                conn.disconnect();
            } catch (java.net.ProtocolException e) {
                System.out.println(method + " -> unsupported by client (" + e.getMessage() + ")");
            }
        }
    }
}
