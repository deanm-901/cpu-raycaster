import org.java_websocket.WebSocket;
import org.java_websocket.handshake.ClientHandshake;
import org.java_websocket.server.WebSocketServer;

import java.net.InetSocketAddress;
import java.nio.ByteBuffer;

public class ServerHost extends WebSocketServer {
    public ServerHost(int port) {
        super(new InetSocketAddress(port));
    }
    @Override
    public void onOpen(WebSocket conn, ClientHandshake handshake) {
        System.out.println(conn.getRemoteSocketAddress() + " has connected");
    }
    @Override
    public void onClose(WebSocket conn, int code, String reason, boolean remote) {
        
    }
    @Override
    public void onMessage(WebSocket conn, ByteBuffer message) {
        byte[] data = new byte[message.remaining()];
        message.get(data);

        System.out.print("received"+data.length+"bytes: ");
        int i = 0;
        for (byte b : data) {
            System.out.printf("0x%02X", b);
            if (i++ % 8 == 0) System.out.print("\n");
        }
    }
}