"""WSL FlowBench adapter for preselected, trusted C++ snapshots. No model or CF API."""
from contextlib import contextmanager
from email.parser import BytesParser
from email.policy import default
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
from pathlib import Path
import subprocess
import tempfile
from threading import Thread


def windows(path):
    return subprocess.check_output(['wslpath', '-w', path.resolve(strict=True)],
                                   text=True).strip()


def duel_evaluator(*, baseline, scorer, cases, reports, sources):
    """Freeze the allowed bytes before listening. Never execute an arbitrary upload."""
    approved = frozenset(sources)
    if not approved or not all(isinstance(s, bytes) and s for s in approved):
        raise ValueError('Expected trusted C++ snapshots as bytes')
    command = ['python.exe', '-BI', windows(Path(__file__).with_name('duel.py')),
               'candidate.cpp', '--baseline', windows(baseline), '--scorer', windows(scorer),
               '--cases', windows(cases), '--report', 'result', '--repeat', '4', '--jobs', '1']
    reports.mkdir(parents=True, exist_ok=False)

    def evaluate(source):
        if source not in approved:
            return {'score': 0, 'report': {'error': 'unknown source'}}
        # A final nomination may repeat an earlier candidate. Re-run, never reuse scores.
        job = Path(tempfile.mkdtemp(prefix='pair-', dir=reports))
        (job / 'candidate.cpp').write_bytes(source)
        with (job / 'duel.log').open('wb') as log:
            run = subprocess.run(command, cwd=job, stdin=subprocess.DEVNULL,
                                 stdout=log, stderr=subprocess.STDOUT)
        result = job / 'result'
        if not (result / 'summary.json').is_file():
            raise RuntimeError(f'Incomplete duel, see {job / "duel.log"}')
        if (result / 'trial.cpp').read_bytes() != source:
            raise RuntimeError('Candidate changed')
        summary = json.loads((result / 'summary.json').read_text())
        if run.returncode or summary['base_failures'] or summary['trial_failures']:
            # FlowBench counts zero and negative deltas as experiments. Only an
            # explicit report.error prevents admission on a failed comparison.
            summary['error'] = 'failed comparison'
        return {'score': summary['total_delta'], 'report': summary}

    return evaluate


@contextmanager
def loopback(evaluate):
    """Accept the single-file multipart requests built by FlowBenchGate.upload."""
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *_):
            pass

        def do_POST(self):
            if self.path != '/submit':
                return self.send_error(404)
            length = int(self.headers.get('Content-Length', '0'))
            if not 0 < length <= 2**20:
                return self.send_error(413)
            header = f"Content-Type: {self.headers.get('Content-Type', '')}\r\n\r\n"
            msg = BytesParser(policy=default).parsebytes(header.encode() + self.rfile.read(length))
            parts = list(msg.iter_parts())
            if len(parts) != 1 or parts[0].get_param('name', header='content-disposition') != 'file':
                return self.send_error(400)
            body = json.dumps(evaluate(parts[0].get_payload(decode=True)), allow_nan=False).encode()
            self.send_response(200)
            self.send_header('Content-Type', 'application/json')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)

    with HTTPServer(('127.0.0.1', 0), Handler) as server:
        thread = Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            yield f'http://127.0.0.1:{server.server_port}'
        finally:
            server.shutdown()
            thread.join()
