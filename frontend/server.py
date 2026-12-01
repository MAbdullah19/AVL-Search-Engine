# server.py
# Tiny web server for the optional browser frontend.
# It does NOT do any searching itself. It runs our C++ program:
#   search --query "<words>"   for a search
#   search --stats             for the index numbers shown at the top of the page
# and turns the output into JSON for the web page. All DSA work stays in C++.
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


def run_program(args):
    """Runs the C++ program with the given arguments and returns its output lines."""
    out = subprocess.run([EXE] + args, cwd=ROOT, capture_output=True, text=True).stdout
    return [line.split("\t") for line in out.splitlines()]


def read_doc(name):
    """Returns the text of one document from the data folder."""
    with open(os.path.join(ROOT, "data", name), encoding="utf-8") as f:
        return f.read().strip()


def run_search(query):
    """Parses the 'TIME' line and the 'name<TAB>score' lines of --query mode."""
    time_ms, results = 0.0, []
    for parts in run_program(["--query", query]):
        if parts[0] == "TIME":
            time_ms = float(parts[1])
        elif len(parts) == 2:
            results.append({"name": parts[0], "score": float(parts[1]), "text": read_doc(parts[0])})
    return {"time_ms": time_ms, "results": results}


def run_stats():
    """Parses the 'KEY<TAB>value' lines of --stats mode and lists the documents."""
    stats = {}
    for parts in run_program(["--stats"]):
        if len(parts) == 2:
            stats[parts[0].lower()] = float(parts[1])
    stats["files"] = sorted(f for f in os.listdir(os.path.join(ROOT, "data")) if f.endswith(".txt"))
    return stats


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        url = urlparse(self.path)
        if url.path == "/api/search":
            query = parse_qs(url.query).get("q", [""])[0]
            self.send_reply(json.dumps(run_search(query)), "application/json")
        elif url.path == "/api/stats":
            self.send_reply(json.dumps(run_stats()), "application/json")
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
