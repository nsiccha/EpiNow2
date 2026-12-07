"""Serve DIR on 127.0.0.1:PORT for browser.html and write each POST
/result?tag=T&kind=K body to OUT/T-K.txt. Exits after kind=done for TAG, or
after TIMEOUT seconds with status 3. Cross-origin isolation headers give the
page fine-grained timers. Usage: serve.py DIR OUT PORT TAG TIMEOUT"""
import http.server
import pathlib
import sys
import threading
import urllib.parse

root, out, port, tag, timeout = sys.argv[1], pathlib.Path(sys.argv[2]), int(sys.argv[3]), \
    sys.argv[4], float(sys.argv[5])
out.mkdir(parents=True, exist_ok=True)
done = threading.Event()


class Handler(http.server.SimpleHTTPRequestHandler):
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map,
                      ".wasm": "application/wasm", ".mjs": "text/javascript"}

    def __init__(self, *a, **k):
        super().__init__(*a, directory=root, **k)

    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def do_POST(self):
        q = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query)
        t, kind = q["tag"][0], q["kind"][0]
        body = self.rfile.read(int(self.headers.get("Content-Length", 0)))
        assert "/" not in t + kind
        (out / f"{t}-{kind}.txt").write_bytes(body)
        self.send_response(204)
        self.end_headers()
        if t == tag and kind == "done":
            done.set()

    def log_message(self, *a):
        pass


server = http.server.ThreadingHTTPServer(("127.0.0.1", port), Handler)
threading.Thread(target=server.serve_forever, daemon=True).start()
ok = done.wait(timeout)
server.shutdown()
sys.exit(0 if ok else 3)
