"""Run tests against a temporary loopback server on an available port."""

import os
import subprocess
import sys
import threading

from werkzeug.serving import make_server

from server import app


def check_example(command, url, expected_status, expected_output):
    result = subprocess.run(
        [command, url], capture_output=True, text=True, timeout=15
    )
    output = result.stdout + result.stderr
    print(output, end="")
    if result.returncode != expected_status or expected_output not in output:
        raise RuntimeError(f"{command}: unexpected result for {url}")


def main():
    server = make_server("127.0.0.1", 0, app)
    thread = threading.Thread(target=server.serve_forever, daemon=True)
    thread.start()
    try:
        host = f"127.0.0.1:{server.server_port}"
        base = f"http://{host}"
        if len(sys.argv) == 2:
            env = {**os.environ, "SIMPLE_HTTP_TEST_HOST": host}
            return subprocess.run(
                [sys.argv[1], "[integration]"], env=env, timeout=60
            ).returncode

        example, raw = sys.argv[1:]
        check_example(example, base + "/users", 0, "Result: 1")
        check_example(example, base + "/missing", 1, "HTTP 404")
        check_example(example, base + "/invalid-json", 1, "parse_error")
        check_example(example, base + "/invalid-id", 1, "Invalid user ID")
        check_example(example, "invalid://unused", 1, "Unsupported protocol")
        check_example(raw, base + "/get", 0, '{"get": "ok"}')
        check_example(raw, base + "/missing", 1, "got 404")
        check_example(raw, "invalid://unused", 1, "Unsupported protocol")
        return 0
    finally:
        server.shutdown()
        thread.join()
        server.server_close()


if __name__ == "__main__":
    sys.exit(main())
