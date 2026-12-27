import argparse
import subprocess
import os
from pathlib import Path


def execute(command, input_data=None, timeout=2):
    return subprocess.run(
        command,
        input=input_data,
        capture_output=True,
        text=True,
        timeout=timeout
    )


def save_failure(directory, seed, input_data, expected, actual):
    directory.mkdir(parents=True, exist_ok=True)

    (directory / "input.txt").write_text(input_data)
    (directory / "expected.txt").write_text(expected)
    (directory / "actual.txt").write_text(actual)

    print(f"Failure saved: {directory}")
    print(f"Seed: {seed}")

def chekc_executable(path: str):
    executable = Path(path)

    if not executable.is_file():
        raise FileNotFoundError(
            f"Executable not found: {path}"
        )

    if not os.access(executable, os.X_OK):
        raise PermissionError(
            f"Executable is not executable: {path}"
        )

def main():
    parser = argparse.ArgumentParser()
    curr_path: Path = Path.cwd()

    parser.add_argument("--gen", type=str, default=curr_path / "gen")
    parser.add_argument("--brute", type=str, default=curr_path / "brute")
    parser.add_argument("--solution", type=str, default=curr_path / "solution")
    parser.add_argument("--rounds", type=int, default=10)
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--timeout", type=float, default=2)

    args = parser.parse_args()

    # 检查对应文件是否存在
    for name in (args.gen, args.brute, args.solution):
        chekc_executable(name)

    failure_dir = Path("failures")

    for i in range(args.rounds):
        seed = args.seed + i

        try:
            # 1. 生成测试数据
            gen = execute([args.gen, str(seed)], timeout=args.timeout)

            if gen.returncode != 0:
                raise RuntimeError(
                    f"Generator failed:\n{gen.stderr}"
                )

            input_data = gen.stdout

            # 2. 运行暴力解
            brute = execute(
                [args.brute],
                input_data,
                args.timeout
            )

            # 3. 运行待测解
            solution = execute(
                [args.solution],
                input_data,
                args.timeout
            )

            if brute.returncode != 0:
                raise RuntimeError(
                    f"Brute failed:\n{brute.stderr}"
                )

            if solution.returncode != 0:
                raise RuntimeError(
                    f"Solution failed:\n{solution.stderr}"
                )

            # 4. 比较输出
            expected = brute.stdout.split()
            actual = solution.stdout.split()

            if expected != actual:
                print(f"Wrong Answer! Round: {i + 1}")

                save_failure(
                    failure_dir,
                    seed,
                    input_data,
                    brute.stdout,
                    solution.stdout
                )
                return

            print(f"Accepted: {i + 1}")

        except subprocess.TimeoutExpired:
            print(f"Time Limit Exceeded! Round: {i + 1}")
            return

        except Exception as e:
            print(f"Error: {e}")
            return

    print(f"All {args.rounds} tests passed!")


if __name__ == "__main__":
    main()