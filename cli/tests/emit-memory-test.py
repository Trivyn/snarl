#!/usr/bin/env python3
"""Writing a report with -o must take memory in proportion to its size.

snarl wrote the report through a serializer that appends to one string, so
memory grew with the square of the output: 2000 results took 33 GB. This
writes a report of 200 results, which took about 500 MB then and takes about
10 MB now, and fails above 100 MB. The size is kept small on purpose, so a
regression fails the test without exhausting the machine.

Usage: emit-memory-test.py path/to/snarl      (standard library only)
"""
import resource
import subprocess
import sys
import tempfile
from pathlib import Path

RESULTS = 200
LIMIT_MB = 100

DATA_HEAD = """\
@prefix ex: <http://example.org/> .
@prefix sh: <http://www.w3.org/ns/shacl#> .
@prefix xsd: <http://www.w3.org/2001/XMLSchema#> .

ex:S a sh:NodeShape ;
    sh:targetClass ex:C ;
    sh:property [ sh:path ex:p ; sh:datatype xsd:integer ] .
"""


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    snarl = str(Path(sys.argv[1]).resolve())
    with tempfile.TemporaryDirectory() as tmp:
        data = Path(tmp) / "data.ttl"
        report = Path(tmp) / "report.ttl"
        nodes = "".join(f'ex:n{i} a ex:C ; ex:p "x{i}" .\n' for i in range(RESULTS))
        data.write_text(DATA_HEAD + nodes)
        run = subprocess.run([snarl, "-q", "-o", str(report), str(data)],
                             capture_output=True, text=True, timeout=60)
        peak = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss
        # ru_maxrss is in bytes on macOS and in kilobytes elsewhere
        peak_mb = peak / (1024 * 1024) if sys.platform == "darwin" else peak / 1024
        if run.returncode != 1:
            print(f"FAIL: exit code {run.returncode}, expected 1\n{run.stdout}{run.stderr}")
            return 1
        written = report.read_text().count("#ValidationResult>")
        if written != RESULTS:
            print(f"FAIL: the report has {written} results, expected {RESULTS}")
            return 1
        if peak_mb > LIMIT_MB:
            print(f"FAIL: peak memory {peak_mb:.0f} MB for {RESULTS} results, limit {LIMIT_MB} MB")
            return 1
        print(f"RESULT: OK ({RESULTS} results written, peak memory {peak_mb:.0f} MB)")
        return 0


if __name__ == "__main__":
    sys.exit(main())
