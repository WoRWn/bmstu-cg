import sys
import json
import subprocess
from datetime import datetime, timezone
import os
import glob

def main():
    program_result = subprocess.run(
        ["./release/app-cli-linux-x64-coverage", "tests/data_in.json"],
        capture_output=True,
        text=True
    )
    
    os.chdir("build/linux-release")
    
    gcda_files = glob.glob("CMakeFiles/**/*.gcda", recursive=True)
    
    total_percent = 0.0
    file_count = 0
    
    for gcda_file in gcda_files:
        gcov_output = subprocess.run(["gcov", gcda_file], capture_output=True, text=True).stdout
        for line in gcov_output.split('\n'):
            if 'Lines executed:' in line:
                percent = float(line.split(':')[1].strip().split('%')[0])
                total_percent += percent
                file_count += 1
                break
    
    os.chdir("../..")
    coverage_percent = total_percent / file_count if file_count > 0 else 0
    
    with open("tests/data_out.json", "r") as f:
        expected_data = json.load(f)
    expected_result = expected_data["result"]
    
    try:
        program_output = json.loads(program_result.stdout)
        output_match = (program_output["result"] == expected_result)
    except:
        output_match = False
    tests_passed = 1 if (program_result.returncode == 0 and output_match) else 0
    
    report = {
        "timestamp": datetime.now(timezone.utc).astimezone().isoformat(),
        "coverage": round(coverage_percent, 3),
        "passed": tests_passed,
        "failed": 1 - tests_passed
    }
    
    with open("out/stud-unit-test-report.json", "w") as f:
        json.dump(report, f, indent=2)
    
    print(json.dumps(report, indent=2))
    
    return 0

if __name__ == "__main__":
    sys.exit(main())