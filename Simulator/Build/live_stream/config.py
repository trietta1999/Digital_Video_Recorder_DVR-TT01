from http.server import HTTPServer, SimpleHTTPRequestHandler
from pathlib import Path
import json
import os

BASE_DIR = Path(__file__).resolve().parent
CONFIG_FILE = BASE_DIR / "livestream_conf.ini"

class Handler(SimpleHTTPRequestHandler):
    def do_POST(self):
        if self.path != "/config":
            self.send_error(404)
            return

        try:
            length = int(self.headers.get("Content-Length", 0))

            if length <= 0 or length > 65536:
                self.send_error(400, "Invalid request size")
                return

            data = json.loads(self.rfile.read(length))
            live_mode = data.get("LiveStreamMode", 0)

            url = data["URL"]
            key = data["Key"]

            if not isinstance(url, str) or not isinstance(key, str):
                raise ValueError("URL and Key must be strings")

            if any(c in value for value in (url, key) for c in "\r\n"):
                raise ValueError("Newlines are not allowed")

            if type(live_mode) is not int or live_mode not in (0, 1):
                raise ValueError("Invalid LiveStreamMode")

            content = (
                f"[Config]\n"
                f"URL={url}\n"
                f"Key={key}\n"
                f"LiveStreamMode={live_mode}\n"
            )

            CONFIG_FILE.write_text(content, encoding="utf-8")

            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(b'{"success": true}')

        except (ValueError, KeyError, TypeError) as e:
            self.send_error(400, str(e))

if __name__ == "__main__":
    os.chdir(BASE_DIR)

    server = HTTPServer(("127.0.0.1", 1235), Handler)

    print("Server running at http://127.0.0.1:1235")
    server.serve_forever()
