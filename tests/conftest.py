import os
import sys
import platform
import pytest
from pathlib import Path

system = platform.system().lower()
machine = platform.machine().lower()
if system == 'windows':
    machine = 'x64'
if system == 'linux' and machine == 'aarch64':
    machine = 'arm64-v8a'
build_path = Path(os.path.realpath(__file__)).parent.parent / 'build' / system / machine / 'release'
sys.path.append(str(build_path))
import libjvl

@pytest.fixture(scope="session")
def data_dir():
    return Path(os.path.realpath(__file__)).parent / 'data'
