import sys,ctypes as c,re
l=c.CDLL('libLLVM-19.so')
P=c.c_void_p
S=c.c_char_p
I=c.c_int
def call(n,t,*a):
 f=getattr(l,'LLVM'+n);f.argtypes=a;f.restype=t;return f
for init in ('TargetInfo','Target','TargetMC','AsmParser','AsmPrinter'):call('InitializeX86'+init,None)()
t=b'x86_64-pc-windows-msvc'
target=P();err=S()
assert not call('GetTargetFromTriple',I,S,P,P)(t,c.byref(target),c.byref(err))
tm=call('CreateTargetMachine',P,P,S,S,S,I,I,I)(target,t,b'generic',b'',2,0,0)
def asm(s,out):
 m=call('ModuleCreateWithName',P,S)(b'win')
 call('SetTarget',None,P,S)(m,t)
 buf=s.encode()
 call('SetModuleInlineAsm2',None,P,S,c.c_size_t)(m,buf,len(buf))
 if call('TargetMachineEmitToFile',I,P,P,S,I,P)(tm,m,out.encode(),1,c.byref(err)):raise Exception(err.value)
def convert(s):
 lines=[];fn='';pending=False;section='.text'
 for r in s.splitlines():
  a=r.strip().replace('@PLT','')
  if not a:continue
  if a.startswith(('.file','.section\t.note','.size','.local','.hidden','.ident')):continue
  if a.startswith('.type'):
   if '@function' in a:fn=a.split()[1].split(',')[0]
   continue
  if a==fn+':':
   lines.append('.seh_proc '+fn)
  if a=='.cfi_startproc':pending=True;continue
  if a=='.cfi_endproc':
   if pending:lines.append('.seh_endprologue');pending=False
   lines.append('.seh_endproc');continue
  if a.startswith('.cfi_'):continue
  if a.startswith('.section') and '.rodata' in a:a='.section .rdata,"dr"'
  if a.startswith('.section') and '.data.rel' in a:a='.data'
  if a in ('.data','.text','.bss') or a.startswith('.section'):section=a
  if a.startswith('.comm'):
   n,size,al=a.split()[1].split(',')
   a='.bss\n.balign '+al+'\n'+n+':\n.zero '+size+'\n'+section
  if a.startswith('.string'):a=a.replace('.string','.asciz',1)
  if pending and a.startswith('pushq') and a.split()[1].startswith('%'):
   lines.extend([a,'.seh_pushreg '+a.split()[1]]);continue
  if pending and a.startswith('subq') and '%rsp' in a:
   lines.extend([a,'.seh_stackalloc '+a.split('$')[1].split(',')[0],'.seh_endprologue']);pending=False;continue
  if pending and (a.startswith(('call','jmp','ret','popq','j'))):
   lines.append('.seh_endprologue');pending=False
  lines.append(a)
 return '\n'.join(lines)+'\n'
if __name__=='__main__':
 src=convert(open(sys.argv[1]).read());open(sys.argv[2]+'.s','w').write(src);asm(src,sys.argv[2])
