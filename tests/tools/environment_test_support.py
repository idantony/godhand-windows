"""Private Python environment mappings for tests; never rewrite the native environment."""
from contextlib import contextmanager
import os
from unittest.mock import patch


@contextmanager
def isolated_environment(values, *, clear=False):
    # patch.dict(os.environ) clears/restores the whole native environment.
    # Python3.9 on Windows then loses inherited empty values, including Git's
    # credential.helper override. Swap only the Python mapping instead. Tools
    # pass explicit child environments, so their override/filter checks remain
    # real while env=None children retain the untouched native environment.
    environment = {} if clear else dict(os.environ)
    environment.update(values)
    with patch.object(os, "environ", environment):
        yield environment
