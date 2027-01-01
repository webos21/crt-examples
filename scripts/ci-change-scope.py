#!/usr/bin/env python3
"""Select native CI unless Git proves a push or pull request changes only documentation."""

import os
from pathlib import Path
import subprocess


def changed_paths():
    event = os.environ['EVENT']
    if event == 'pull_request':
        revision = f"{os.environ['PR_BASE']}...{os.environ['PR_HEAD']}"
    elif event == 'push':
        revision = f"{os.environ['PUSH_BEFORE']}..{os.environ['PUSH_HEAD']}"
    else:
        return []
    # Count both paths of a rename so moving runtime inputs under docs/ still runs CI.
    result = subprocess.run(['git', 'diff', '--name-only', '-z', '--no-renames', revision, '--'],
                            capture_output=True)
    if result.returncode != 0:
        return []
    return os.fsdecode(result.stdout).rstrip('\0').split('\0') if result.stdout else []


def main():
    paths = changed_paths()
    build = not paths or any(not (path.startswith('docs/') or path.lower().endswith('.md')) for path in paths)
    print(f"build={str(build).lower()}, changed={paths!r}")
    with Path(os.environ['GITHUB_OUTPUT']).open('a', encoding='utf-8') as output:
        print(f"build={str(build).lower()}", file=output)


if __name__ == '__main__':
    main()
