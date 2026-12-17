"""Embed a picasso-produced SHBIN with the alignment expected by DVLB_ParseFile."""
from pathlib import Path
import sys
src, dst = map(Path, sys.argv[1:])
data = src.read_bytes()
assert data[:4] == b'DVLB' and len(data) % 4 == 0
rows = [','.join(str(v) for v in data[i:i+16]) for i in range(0,len(data),16)]
dst.write_text('#pragma once\n#include <cstdint>\nalignas(4) inline const uint8_t probe_shbin[] = {\n'+',\n'.join(rows)+'\n};\ninline constexpr unsigned probe_shbin_size = sizeof(probe_shbin);\n', encoding='utf-8')
