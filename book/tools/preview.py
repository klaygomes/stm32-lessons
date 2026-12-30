import functools
import http.server
import pathlib

PREVIEW = pathlib.Path(__file__).resolve().parents[2] / "preview"


class FreshFiles(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def log_message(self, *args):
        pass


print("http://localhost:4322/")
http.server.ThreadingHTTPServer(("127.0.0.1", 4322), functools.partial(FreshFiles, directory=PREVIEW)).serve_forever()
