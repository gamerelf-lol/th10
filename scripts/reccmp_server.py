import os
import subprocess
import time
from http.server import HTTPServer, BaseHTTPRequestHandler
import tempfile
import threading
import hashlib
import base64

class ReccmpHTTPHandler(BaseHTTPRequestHandler):
    # https://developer.mozilla.org/en-US/docs/Web/API/WebSockets_API/Writing_WebSocket_servers#server_handshake_response
    def handle_ws_connection(self):
        upgrade = self.headers["Upgrade"]
        connection = self.headers["Connection"]
        key = self.headers["Sec-WebSocket-Key"]

        if upgrade == "websocket" and connection == "Upgrade" and key is not None:
            websocket_guid = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"
            self.send_response(101)
            self.send_header("Upgrade", "websocket")
            self.send_header("Connection", "Upgrade")
            accept_key = hashlib.sha1(bytes(key + websocket_guid, "utf-8")).digest()
            # dumb
            self.send_header("Sec-WebSocket-Accept", base64.b64encode(accept_key).decode("utf-8"))
        else:
            self.send_response(400)

        self.end_headers()

    def do_GET(self):
        global reccmp_html_report

        if self.path == "/ws":
            self.handle_ws_connection()
            return

        if (self.path not in ["/", "/script.js"]):
            self.send_response(404)
            self.end_headers()
            self.wfile.write(bytes("404 Not Found\r\n", "utf-8"))
            return

        file_contents = ""

        path = "build/report.html"

        if self.path.endswith("script.js"):
            path = "scripts/reccmp_client.js"
        
        with open(path, "r", encoding="utf-8") as f:
            file_contents = f.read()

        if self.path == "/":
            file_contents = file_contents.replace("</body>", "<script src=\"script.js\"></script>\n</body>")
            pass

        encoded = bytes(file_contents, "utf-8")

        self.send_response(200)
        self.send_header("Content-Type", "text/html")
        self.send_header("Content-Length", str(len(encoded)))
        self.end_headers()
        self.wfile.write(encoded)

def main():
    http_server = HTTPServer(("0.0.0.0", 8000), ReccmpHTTPHandler)
    http_thread = threading.Thread(target=http_server.serve_forever, daemon=True)
    http_thread.start()

    print("Starting reccmp HTTP server...")

    try:
        while True:
            time.sleep(2)
            pass
    except KeyboardInterrupt:
        pass

    print("Exiting...")
    http_server.shutdown()
    http_server.server_close()
    http_thread.join()

if __name__ == "__main__":
    main()
