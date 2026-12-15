"""Build a real Git repository once per test class, never share writable files."""
from pathlib import Path
import shutil
import subprocess
import tempfile


def git_template(cls, name, email, *, directory=None):
    temporary = tempfile.TemporaryDirectory(dir=directory)
    cls.addClassCleanup(temporary.cleanup)
    root = Path(temporary.name).resolve()
    subprocess.check_call(['git', 'init', '-q'], cwd=root)
    for key, value in [('core.autocrlf', 'false'), ('user.name', name), ('user.email', email)]:
        subprocess.check_call(['git', 'config', key, value], cwd=root)
    return root


def private_repo(case, template):
    temporary = tempfile.TemporaryDirectory(dir=template.parent)
    case.addCleanup(temporary.cleanup)
    # Include the entire .git directory. A worktree or a local clone can share
    # config, refs or object files with the template.
    return shutil.copytree(template, Path(temporary.name) / 'repo', symlinks=True)
