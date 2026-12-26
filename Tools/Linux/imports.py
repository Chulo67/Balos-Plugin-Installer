from coff import asm
import os,subprocess as sp
def lib(dll,syms):
 out='obj/'+dll
 open(out+'.def','w').write('LIBRARY '+dll+'.dll\nEXPORTS\n'+'\n'.join(syms)+'\n')
 asm('.text\n'+''.join('.globl '+n+'\n'+n+':\n ret\n' for n in syms),out+'_def.obj')
 sp.run(['ld','-mi386pep','--dll','-e','0','--out-implib',out+'.a','-o',out+'_build.dll',out+'.def',out+'_def.obj'],check=True)
if __name__=='__main__':
 for line in open('cross/imports.txt'):
  if line.strip():
   dll,*syms=line.split();lib(dll,syms)
