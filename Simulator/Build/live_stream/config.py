"""
Livestream configuration server (port 1235) protected by HTTP Basic Authentication.

Endpoints
---------
GET  /        Serve static files from this directory (behaviour inherited from
              SimpleHTTPRequestHandler). Authentication required.
GET  /logout  Drop the credentials cached by the browser (new realm) and challenge
              again, so the login popup appears immediately.
POST /config  Validate the supplied JSON body and write it to livestream_conf.ini.
              Authentication required.

How the browser popup works
---------------------------
1. Every request first passes through Handler._is_authenticated().
2. When that returns False, Handler._request_auth() answers "401 Unauthorized" with
   a "WWW-Authenticate: Basic realm=..." header. That header is the trigger that
   makes the browser show its native User name / Password dialog.
3. The browser retries the very same URL with "Authorization: Basic
   base64(user:pass)", which the server decodes and compares with USERNAME/PASSWORD.
"""

import base64   # decodes the base64 payload of the "Authorization: Basic ..." header
import json     # parses and validates the JSON body sent to POST /config
import os       # used to chdir() so static files are served from this folder
import secrets  # secrets.compare_digest() -> constant-time credential comparison
from http.server import HTTPServer, SimpleHTTPRequestHandler
from pathlib import Path

# Absolute folder of this script. Static files are served from here and the config
# file is written here, regardless of the shell's current working directory.
BASE_DIR = Path(__file__).resolve().parent

# File written by POST /config and read by the livestream application.
CONFIG_FILE = BASE_DIR / "livestream_conf.ini"

# ---------------------------------------------------------------------------
# Configuration
# ---------------------------------------------------------------------------
HOST = "0.0.0.0"   # Bind address. Use "0.0.0.0" to accept connections from other machines.
PORT = 1235          # TCP port the server listens on.

# Credentials required by HTTP Basic Authentication.
# NOTE: Basic Auth transmits them base64-encoded, i.e. NOT encrypted -> put the
#       server behind HTTPS whenever the network is not fully trusted.
USERNAME = os.environ['COMPUTERNAME']
PASSWORD = os.environ['COMPUTERNAME']

# Realm shown inside the browser's login dialog. It also scopes the credentials the
# browser caches, so changing it forces clients to ask for the password again.
REALM = "Livestream configuration"

# Basic Auth has no logout: credentials are cached by the browser per (origin + realm)
# and are replayed automatically, even in a freshly opened tab. Sending a NEW realm
# string is the only server-side way to invalidate that cache - the browser then finds
# no stored credentials for the unknown realm and prompts again. /logout bumps this
# counter, which is appended to the realm inside the 401 challenge (_current_realm()).
_realm_epoch = 0


def _current_realm() -> str:
    """Return the realm advertised in the 401 "WWW-Authenticate" header.

    Before any /logout call this is exactly REALM, so normal behaviour is unchanged.
    Afterwards it becomes e.g. "Livestream configuration#1", "#2", ... and every bump
    makes the credentials cached earlier by the browser stale.
    """
    return REALM if _realm_epoch == 0 else f"{REALM}#{_realm_epoch}"


def _bump_realm() -> None:
    """Switch to a new realm so the browser must ask for the password again."""
    global _realm_epoch
    _realm_epoch += 1


class Handler(SimpleHTTPRequestHandler):
    """Static file handler extended with HTTP Basic Auth on every request.

    SimpleHTTPRequestHandler already implements GET/HEAD (directory listing and file
    download); this subclass only adds authentication in front of that behaviour:
      * _is_authenticated() validates the "Authorization" header,
      * _request_auth() sends "401 Unauthorized" to open the browser login dialog,
      * do_GET / do_HEAD gate the inherited static file serving behind authentication,
      * do_POST gates the /config endpoint behind authentication.
    """

    # Value sent in the "Server:" response header.
    server_version = "LivestreamConfigServer/1.1"

    # ------------------------------------------------------------------ auth
    def _is_authenticated(self) -> bool:
        """Return True only when the request carries valid Basic Auth credentials.

        Steps (every failure just returns False, so the caller replies with 401):
          1. Read the "Authorization" header, e.g. "Basic YWRtaW46MTIzNDU2".
          2. Split it on the first space into scheme + base64 payload. Any scheme
             other than "basic" (case-insensitive) is rejected.
          3. base64-decode the payload into the "user:password" UTF-8 string. A
             malformed payload raises ValueError (binascii.Error) or
             UnicodeDecodeError and is treated as "not authenticated".
          4. Split the decoded string at the FIRST ':' only, so a password may
             itself contain ':' characters. A missing ':' means invalid input.
          5. Compare both parts with the configured credentials through
             secrets.compare_digest(): constant-time, so it does not leak how many
             leading characters matched (timing attack).
        """
        # A missing header yields "" and therefore fails the scheme check below.
        header = self.headers.get("Authorization", "")

        # partition(" ") -> (before, separator, after); the separator is ignored.
        scheme, _, encoded = header.partition(" ")
        if scheme.lower() != "basic" or not encoded:
            return False

        try:
            decoded = base64.b64decode(encoded).decode("utf-8")
        except (ValueError, UnicodeDecodeError):
            # Invalid base64 or non-UTF-8 bytes: unauthenticated, never crash.
            return False

        user, sep, pwd = decoded.partition(":")
        if not sep:
            # No ':' separator -> the decoded value is not "user:password".
            return False

        # Constant-time comparison avoids a timing side channel on the credentials.
        user_ok = secrets.compare_digest(user, USERNAME)
        pwd_ok = secrets.compare_digest(pwd, PASSWORD)
        return user_ok and pwd_ok

    def _request_auth(self) -> None:
        """Reply 401 + WWW-Authenticate so the browser opens its login dialog.

        The "WWW-Authenticate" header is the entire mechanism: a browser receiving a
        401 that carries 'Basic realm="..."' pops up its native credentials dialog and
        retries the same URL with the typed credentials. Pure API clients simply get
        the 401 and must send the "Authorization" header themselves.
        """
        # The POST body (if any) is intentionally not read here, so this connection
        # must not be reused for another request.
        self.close_connection = True

        # Small human-readable page for clients that do not implement Basic Auth.
        body = (
            "<!DOCTYPE html><html lang='en'><head><meta charset='UTF-8'>"
            "<title>401 Unauthorized</title></head><body>"
            "<h1>401 Unauthorized</h1>"
            "<p>You need to log in to use this server.</p>"
            "</body></html>"
        ).encode("utf-8")

        self.send_response(401)
        # This single header tells the browser to show the User name / Password popup.
        # "charset=UTF-8" lets non-ASCII passwords be decoded correctly.
        # The realm comes from _current_realm() so /logout can invalidate the cache.
        self.send_header(
            "WWW-Authenticate", f'Basic realm="{_current_realm()}", charset="UTF-8"'
        )
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        # Never cache the challenge, otherwise a stale 401 could be replayed.
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    # ---------------------------------------------------------------- GET / HEAD
    def do_GET(self):  # noqa: N802 (method name imposed by http.server)
        """Serve a static resource, but only after successful authentication.

        Authentication is checked BEFORE any file lookup, so an unauthenticated
        client can neither list the directory nor download the HTML/ini/py files.
        """
        # Logout pseudo-endpoint, handled before anything else and never serves files.
        # It is intentionally NOT protected: /logout must work even when the browser
        # still replays old credentials, because bumping the realm is what makes them
        # stale. The client always gets a 401 afterwards, i.e. a fresh login popup.
        if self.path.split("?", 1)[0] == "/logout":
            _bump_realm()
            print("Logout: realm changed -> browser must log in again")
            self._request_auth()
            return

        if not self._is_authenticated():
            # Unauthenticated -> challenge the client and serve nothing at all.
            self._request_auth()
            return
        # Credentials are valid: delegate to the inherited implementation, which
        # produces the directory listing / file download and the 404 for bad paths.
        super().do_GET()

    def do_HEAD(self):  # noqa: N802
        """Same gate as do_GET for clients that only request the response headers.

        HEAD must be protected too, otherwise the Content-Length/file existence
        leaks information without any credentials.
        """
        if not self._is_authenticated():
            self._request_auth()
            return
        super().do_HEAD()

    # ------------------------------------------------------------ POST /config
    def do_POST(self):  # noqa: N802
        """Validate the JSON body and persist it to livestream_conf.ini.

        Request : POST /config with {"URL": str, "Key": str, "LiveStreamMode": 0|1}
        Replies : 401 -> missing/invalid credentials (browser shows the login popup)
                  404 -> any path other than /config
                  400 -> bad body size, malformed JSON, missing/invalid field
                  200 -> {"success": true} once the ini file has been written
        """
        # Authentication is checked first: unauthenticated callers must not learn
        # which paths exist.
        if not self._is_authenticated():
            self._request_auth()
            return

        # Only /config accepts POST; every other path is "not implemented".
        if self.path != "/config":
            self.send_error(404)
            return

        # Parsing/validation failures are converted into 400 by the except clause at
        # the bottom, so a bad request never crashes the handler thread.
        try:
            # Trust the declared body size, but never read an unbounded amount.
            # int() raises ValueError for a non-numeric Content-Length -> 400.
            length = int(self.headers.get("Content-Length", 0))

            # Reject empty bodies and anything larger than 64 KiB (DoS guard).
            if length <= 0 or length > 65536:
                self.send_error(400, "Invalid request size")
                return

            # Read exactly `length` bytes from the socket and parse them as JSON.
            # Syntax errors raise json.JSONDecodeError (a ValueError subclass).
            # NOTE: the body is expected to be a JSON object, because .get() is used
            #       on the parsed value below.
            data = json.loads(self.rfile.read(length))

            # LiveStreamMode is optional and defaults to 0 (= disabled).
            live_mode = data.get("LiveStreamMode", 0)

            # URL and Key are mandatory: a missing key raises KeyError -> 400.
            url = data["URL"]
            key = data["Key"]

            # Both values must be JSON strings (no numbers, no null, no objects).
            if not isinstance(url, str) or not isinstance(key, str):
                raise ValueError("URL and Key must be strings")

            # Refuse CR/LF so a value cannot break out of its "Name=value" line and
            # inject extra keys into the generated ini file (ini injection).
            if any(c in value for value in (url, key) for c in "\r\n"):
                raise ValueError("Newlines are not allowed")

            # `type(...) is int` instead of isinstance() on purpose: True/False are
            # ints in Python, and booleans must not be accepted as a stream mode.
            if type(live_mode) is not int or live_mode not in (0, 1):
                raise ValueError("Invalid LiveStreamMode")

            # Build the ini content only after every input passed validation.
            content = (
                f"[Config]\n"
                f"URL={url}\n"
                f"Key={key}\n"
                f"LiveStreamMode={live_mode}\n"
            )

            # Overwrite the configuration file atomically enough for this use case:
            # the whole text is written in a single call with a fixed encoding.
            CONFIG_FILE.write_text(content, encoding="utf-8")

            # Success reply, sent as JSON so API clients can parse it directly.
            body = b'{"success": true}'
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        except (ValueError, KeyError, TypeError) as e:
            # ValueError : malformed JSON / failed validation
            # KeyError   : "URL" or "Key" missing from the body
            # TypeError  : body decoded to an unexpected type
            # The detailed reason is returned as the error message for easier debugging.
            self.send_error(400, str(e))


def main() -> None:
    """Start the HTTP server and block until Ctrl + C is pressed."""
    # Serve static files relative to this script instead of the shell's directory.
    os.chdir(BASE_DIR)

    # HTTPServer is single-threaded: one request is handled at a time, which also
    # serialises the writes to CONFIG_FILE (no concurrent write races).
    server = HTTPServer((HOST, PORT), Handler)

    print("=" * 58)
    print(" Server is running at: http://%s:%d/" % (HOST, PORT))
    print(" User name: %s   |   Password: %s" % (USERNAME, PASSWORD))
    # Closing a tab does NOT clear the browser's Basic Auth cache. Visiting /logout
    # does, because the server switches to a new realm -> the browser must prompt.
    print(" Relogin at: http://%s:%d/logout" % (HOST, PORT))
    print("=" * 58)

    try:
        server.serve_forever()  # blocking accept loop
    except KeyboardInterrupt:
        print("\nStopping server...")
    finally:
        # Release the listening socket and the port even on an unexpected exit.
        server.server_close()
        print("Server stopped.")


if __name__ == "__main__":
    main()
