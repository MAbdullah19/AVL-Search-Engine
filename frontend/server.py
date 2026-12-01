# server.py
# Tiny web server for the optional browser frontend.
# It does NOT do any searching itself: for every query it runs our C++ program
#   search --query "<words>"
# and turns its output into JSON for the web page. All DSA work stays in C++.
#
# Run from the search_engine folder (after building with make):
#   python frontend/server.py
# then open http://127.0.0.1:8000

import json
import os
import subprocess
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # search_engine/
EXE = os.path.join(ROOT, "search.exe" if os.name == "nt" else "search")
PAGE = os.path.join(ROOT, "frontend", "index.html")


def run_search(query):
    """Runs the C++ program and parses its 'TIME' line and 'name<TAB>score' lines."""
    out = subprocess.run([EXE, "--query", query], cwd=ROOT,
                         capture_output=True, text=True).stdout
    time_ms, results = 0.0, []
    for line in out.splitlines():
        parts = line.split("\t")
        if parts[0] == "TIME":
            time_ms = float(parts[1])
        elif len(parts) == 2:
            name, score = parts[0], float(parts[1])
            with open(os.path.join(ROOT, "data", name), encoding="utf-8") as f:
                snippet = f.read(180).strip() + "..."
            results.append({"name": name, "score": score, "snippet": snippet})
    return {"time_ms": time_ms, "results": results}


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        url = urlparse(self.path)
        if url.path == "/api/search":
            query = parse_qs(url.query).get("q", [""])[0]
            self.send_reply(json.dumps(run_search(query)), "application/json")
        else:
            with open(PAGE, encoding="utf-8") as f:
                self.send_reply(f.read(), "text/html")

    def send_reply(self, text, content_type):
        body = text.encode("utf-8")
        self.send_response(200)
        self.send_header("Content-Type", content_type + "; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


if __name__ == "__main__":
    if not os.path.exists(EXE):
        print("Build the C++ program first (make / mingw32-make).")
    else:
        # 127.0.0.1 (not "localhost"): some browsers try IPv6 ::1 first and hang
        print("Open http://127.0.0.1:8000  (Ctrl+C to stop)")
        HTTPServer(("127.0.0.1", 8000), Handler).serve_forever()
