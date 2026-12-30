#!/usr/bin/env python3
"""Biên dịch và chạy kiểm thử tự động toàn bộ 350 bài tập C++11."""
import os
import sys
import shutil
import subprocess
import tempfile

REPO_ROOT = os.path.dirname(os.path.abspath(__file__))

def find_gpp():
    g = shutil.which("g++")
    if g:
        return g
    candidates = [
        r"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe",
        r"C:\msys64\ucrt64\bin\g++.exe",
        r"C:\msys64\mingw64\bin\g++.exe",
        r"C:\MinGW\bin\g++.exe",
    ]
    for c in candidates:
        if os.path.exists(c):
            return c
    return None

def main():
    gpp = find_gpp()
    if not gpp:
        print("Khong tim thay trinh bien dich g++. Hay cai MinGW/Dev-C++/GCC va them vao PATH.")
        sys.exit(1)

    week_filter = sys.argv[1] if len(sys.argv) > 1 else None
    cpp_files = []
    for root, dirs, files in os.walk(REPO_ROOT):
        dirs.sort()
        if "main.cpp" in files:
            rel = os.path.relpath(root, REPO_ROOT)
            if week_filter and not rel.startswith(week_filter):
                continue
            cpp_files.append(os.path.join(root, "main.cpp"))

    passed, failed = 0, []
    with tempfile.TemporaryDirectory() as tmpdir:
        for idx, cpp in enumerate(cpp_files, 1):
            rel = os.path.relpath(os.path.dirname(cpp), REPO_ROOT)
            exe = os.path.join(tmpdir, f"test_{idx}.exe" if os.name == "nt" else f"test_{idx}")
            comp = subprocess.run([gpp, "-std=c++11", "-Wall", cpp, "-o", exe], capture_output=True, text=True)
            if comp.returncode != 0:
                failed.append((rel, "COMPILE ERROR", comp.stderr[:200]))
                print(f"[FAIL] {rel} (compile)")
                continue
            run = subprocess.run([exe], capture_output=True, text=True, timeout=10)
            if run.returncode != 0:
                failed.append((rel, f"RUNTIME RC={run.returncode}", run.stderr[:200]))
                print(f"[FAIL] {rel} (runtime)")
            else:
                passed += 1
                if idx % 25 == 0 or idx == len(cpp_files):
                    print(f"Progress: {idx}/{len(cpp_files)} (passed={passed}, failed={len(failed)})")

    print(f"\nTONG KET: {passed}/{len(cpp_files)} bai PASS, {len(failed)} bai FAIL.")
    for item in failed:
        print(" -", item)
    sys.exit(0 if not failed else 1)

if __name__ == "__main__":
    main()
