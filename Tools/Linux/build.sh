set -e
mkdir -p obj
gcc -S -std=c11 -Wall -Wextra -Werror -Wno-misleading-indentation -Wno-array-bounds -Wframe-larger-than=3500 -Os -ffreestanding -fno-builtin -fpie -mabi=ms -fshort-wchar -maccumulate-outgoing-args -fno-ident -mno-red-zone -mgeneral-regs-only -fno-shrink-wrap -fno-shrink-wrap-separate -fno-optimize-sibling-calls -fno-stack-protector -fno-reorder-blocks-and-partition -fno-jump-tables -fno-tree-loop-distribute-patterns -o obj/ui.s src/Balos.c
python3 cross/coff.py obj/ui.s obj/ui.obj
python3 - <<'PY'
from collections import defaultdict
import re
m=defaultdict(list)
for dll,fn in re.findall('^API\\((\\w+),[^,]+,(\\w+),',open('cross/win.h').read(),re.M):m[dll].append(fn)
with open('cross/imports.txt','w') as f:
 for dll,syms in m.items():print(dll,*syms,file=f)
PY
python3 cross/imports.py
ld -mi386pep -e entry -s --nxcompat --dynamicbase --enable-reloc-section --high-entropy-va --subsystem windows:6.1 --image-base 0x140000000 -o BalosPluginInstaller.exe obj/ui.obj "$@" obj/*.a
file BalosPluginInstaller.exe
