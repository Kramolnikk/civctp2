"""Build and run the two headless tests from an x86 MSVC developer environment."""
import argparse
from pathlib import Path
from shutil import copyfile
import subprocess
import tempfile

TESTS = Path(__file__).resolve().parent
REPO = TESTS.parent
ANET = REPO / "ctp2_code/libs/anet"
LOOP = ANET / "src/win/wloop"
ROSTER = REPO / "ctp2_code/ui/netshell/ChimeraRoster.cpp"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=Path(tempfile.gettempdir()))
    root = parser.parse_args().output.resolve()
    root.mkdir(parents=True, exist_ok=True)
    trial = Path(tempfile.mkdtemp(prefix="chimera-", dir=root))
    print(f"Test directory: {trial}", flush=True)

    def build(*args):
        subprocess.run(["cl.exe", "/nologo", *args], cwd=trial, check=True)

    build("/EHsc", "/W4", "/WX", "/Fe:roster-test.exe", TESTS / "chimera_roster.cpp", ROSTER)
    subprocess.run([trial / "roster-test.exe"], cwd=trial, check=True)

    # The historical driver binary uses an old debug CRT. Build it for this toolchain.
    build("/LD", "/MT", "/O2", "/Zp1", "/DWIN32", "/D_WINDOWS", "/DNDEBUG", "/DDYNALINK",
          "/Ddp_ANET2", "/DWINDOWS_IGNORE_PACKING_MISMATCH", "/D_CRT_SECURE_NO_WARNINGS",
          f"/I{ANET / 'h'}", f"/I{ANET / 'src/win/h'}", "/Fe:wloop2.dll",
          LOOP / "loop.c", LOOP / "loopwin.c", ANET / "src/win/main/ddprint.c",
          LOOP / "wloop2/wloopi.res", "wsock32.lib", "user32.lib", "advapi32.lib")
    build("/EHsc", "/DWIN32", "/Ddp_ANET2", "/DDP_DLL", "/D_CRT_SECURE_NO_WARNINGS",
          f"/I{ANET / 'h'}", "/Fe:anet-test.exe", TESTS / "chimera_anet.cpp", ROSTER,
          ANET / "win/lib/anet2.lib")
    # Use the DLL from the game build being tested.
    copyfile(REPO / "ctp2_code/ctp/anet2.dll", trial / "anet2.dll")

    jobs = []
    try:
        for role in ("host", "dual", "single"):
            with (trial / f"{role}.log").open("wb") as log:
                process = subprocess.Popen([trial / "anet-test.exe", role], cwd=trial,
                                           stdout=log, stderr=subprocess.STDOUT,
                                           creationflags=subprocess.CREATE_NO_WINDOW)
                jobs.append((role, process))
        failed = []
        for role, process in jobs:
            code = process.wait(timeout=60)
            print((trial / f"{role}.log").read_text(encoding="ascii"), end="")
            if code:
                failed.append(f"{role} ({code})")
        if failed:
            raise SystemExit("ANet test failed: " + ", ".join(failed))
    finally:
        for _, process in jobs:
            if process.poll() is None:
                process.kill()
            process.wait()


if __name__ == "__main__":
    main()
