import os
import sys
import platform
import pytest
from pathlib import Path

sys.path.append(str(Path(os.path.realpath(__file__)).parent.parent / 'build' / sys.platform / platform.machine() / 'release'))
import libjvl

@pytest.fixture(scope="session")
def data_dir():
    return Path(os.path.realpath(__file__)).parent / 'data'
