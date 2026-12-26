import struct,subprocess
from coff import asm
from pathlib import Path
def enc(t):return (t+'\0').encode('utf-16le')
def al(b):return b+b'\0'*(-len(b)%4)
def node(name,val=b'',children=(),txt=1):
 b=al(struct.pack('<HHH',0,len(val)//(1+txt),txt)+enc(name))+val
 for child in children:b=al(b)+child
 return struct.pack('<H',len(b))+b[2:]
fixed=struct.pack('<13I',0xfeef04bd,65536,65538,0,65538,0,63,0,0x40004,1,0,0,0)
texts={'CompanyName':'Balos','FileVersion':'1.2.0.0','ProductVersion':'1.2.0.0','FileDescription':'Balos Plugin Installer','ProductName':'Balos Plugin Installer','OriginalFilename':'BalosPluginInstaller.exe'}
st=node('StringFileInfo',children=[node('040904B0',children=[node(k,enc(v)) for k,v in texts.items()])])
var=node('VarFileInfo',children=[node('Translation',struct.pack('<HH',0x409,1200),txt=0)])
ver=node('VS_VERSION_INFO',fixed,[st,var],0)
sizes=[16,32,48,256]
header=struct.pack('<HHH',0,1,len(sizes))
ico=group=header
pngs={}
for i,s in enumerate(sizes,1):
 file=f'obj/icon{s}.png'
 subprocess.run(['inkscape','src/balos.svg','-w',str(s),'-o',file],check=True)
 b=Path(file).read_bytes();common=struct.pack('<4BHHI',s%256,s%256,0,0,1,32,len(b))
 group+=common+struct.pack('<H',i)
 ico+=common+struct.pack('<I',6+len(sizes)*16+sum(map(len,pngs.values())))
 pngs[i]=b
Path('src/balos.ico').write_bytes(ico+b''.join(pngs.values()))
data={3:pngs,14:{1:group},16:{1:ver},24:{1:Path('src/balos.manifest').read_bytes()}}
lines=['.section .rdata,"dr"','.quad entry','.section .rsrc,"dr"']
def directory(label,values,child):
 lines.extend([f'{label}:','.long 0,0,0',f'.short 0,{len(values)}'])
 for k,to in values:lines.append(f'.long {k},{to}-root'+('+0x80000000' if child else ''))
directory('root',[(k,f't{k}') for k in data],True)
for k,v in data.items():directory(f't{k}',[(n,f'g{k}n{n}') for n in v],True)
for k,v in data.items():
 for n in v:directory(f'g{k}n{n}',[(1033,f'e{k}n{n}')],False)
for k,v in data.items():
 for n,b in v.items():lines.extend([f'e{k}n{n}:',f'.rva d{k}n{n}',f'.long {len(b)},0,0'])
for k,v in data.items():
 for n,b in v.items():
  lines+=['.balign 4',f'd{k}n{n}:']
  for t in range(0,len(b),50):lines.append('.byte '+','.join(str(x) for x in b[t:t+50]))
asm('\n'.join(lines)+'\n','obj/res.obj')
